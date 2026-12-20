# Adding Lua bindings

This guide is based on the binding mechanism in `ScriptRuntime.cpp`. It does not
use reflection or a generated binding framework.

## State and registration

`ScriptRuntime::Start()` creates a Lua state for each enabled script:

```cpp
instance.state = luaL_newstate();
RegisterApi(instance.state);
```

`RegisterApi` is where all engine globals and tables are exposed.

## C function shape

Every binding is a C function:

```cpp
int MyFunction(lua_State* state);
```

Arguments are read from positive stack positions.

```cpp
if (!lua_isnumber(state, 1)) {
    return luaL_error(state, "engine.clamp expects a number");
}
lua_Number value = lua_tonumber(state, 1);
```

The function pushes every return value and returns the number of returns:

```cpp
lua_pushnumber(state, result);
return 1;
```

## Runtime closure

Bindings that need `ScriptRuntime`, input callbacks, logging, or the current
object use `PushRuntimeFunction`:

```cpp
void PushRuntimeFunction(
    lua_State* state,
    ScriptRuntime* runtime,
    lua_CFunction function) {
    lua_pushlightuserdata(state, runtime);
    lua_pushcclosure(state, function, 1);
}
```

The C function retrieves the runtime from its first upvalue:

```cpp
ScriptRuntime* runtime =
    static_cast<ScriptRuntime*>(
        lua_touserdata(state, LUA_REGISTRYINDEX - 1));
```

## Complete example

### 1. Declare

Add this private declaration to `ScriptRuntime.h`:

```cpp
static int Clamp(lua_State* state);
```

### 2. Implement

Add this implementation to `ScriptRuntime.cpp`:

```cpp
int ScriptRuntime::Clamp(lua_State* state) {
    float value = 0.0f;
    float minimum = 0.0f;
    float maximum = 0.0f;

    if (!ReadFiniteNumber(state, 1, value) ||
        !ReadFiniteNumber(state, 2, minimum) ||
        !ReadFiniteNumber(state, 3, maximum)) {
        return luaL_error(
            state,
            "engine.clamp expects three finite numbers");
    }
    if (minimum > maximum) {
        return luaL_error(
            state,
            "engine.clamp minimum must not exceed maximum");
    }

    lua_pushnumber(
        state,
        static_cast<lua_Number>(std::clamp(value, minimum, maximum)));
    return 1;
}
```

`ReadFiniteNumber` and `std::clamp` are source patterns already used or available
in the runtime file.

### 3. Register

Inside `ScriptRuntime::RegisterApi`:

```cpp
lua_newtable(state);
PushRuntimeFunction(state, this, Clamp);
lua_setfield(state, -2, "clamp");
lua_setglobal(state, "engine");
```

For a one-time global:

```cpp
PushRuntimeFunction(state, this, Clamp);
lua_setglobal(state, "clamp");
```

### 4. Call from Lua

```lua
function start()
    local speed = engine.clamp(12, 0, 10)
    print("speed", speed)
end
```

Expected output:

```text
speed 10
```

## Object APIs

Use `CurrentObject(state)` to obtain the attached `GameObject`:

```cpp
GameObject* object = CurrentObject(state);
if (object == nullptr) {
    return luaL_error(state, "script object no longer exists");
}
object->transform.position.y += 1.0f;
```

This pointer is valid only during the Lua callback. Do not store it across Lua
states or frame boundaries.

## Component APIs

Component access has to read `GameObject` fields directly. The engine has no
userdata wrapper or component registry.

```cpp
int ScriptRuntime::IsTrigger(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "script object no longer exists");
    }
    lua_pushboolean(
        state,
        object->hasCollider && object->collider.isTrigger);
    return 1;
}
```

Register under `collider`:

```cpp
lua_newtable(state);
PushRuntimeFunction(state, this, IsTrigger);
lua_setfield(state, -2, "is_trigger");
lua_setglobal(state, "collider");
```

Lua usage:

```lua
if collider.is_trigger() then
    print("current object is a trigger")
end
```

## Objects and userdata

The engine does not currently expose `GameObject*` as Lua userdata, so object
metatables, properties, and methods are not available. A userdata wrapper would
need a separate design for lifetime, metatables, `__gc`, and pointer validation.

## Editor completion

After adding a binding, update `LuaCodeEditor::ApiEntries` with its label,
signature, and description. Add table context to
`LuaCodeEditor::CompletionCandidates` if necessary.

## Testing

Add a test in `Tests/SceneSerializerTests.cpp` or a dedicated runtime test:

```cpp
Engine::Scene scene("Lua API test");
Engine::GameObject& object =
    scene.CreateObject(Engine::ObjectType::Empty, "Test");
object.hasScript = true;
object.script.source =
    "function start()\n"
    "    print(engine.clamp(12, 0, 10))\n"
    "end\n";

Engine::ScriptRuntime runtime(
    scene,
    [](const std::string&) { return false; },
    [](const std::string&) { return false; });

std::string error;
if (!runtime.Start(error)) {
    // The test should report error.
}
```
