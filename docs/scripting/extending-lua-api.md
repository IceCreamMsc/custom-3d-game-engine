# Extending the Lua API

This guide explains how to add C++ functions to the Lua runtime using the binding
architecture that exists in `Engine::ScriptRuntime`.

No registration framework, reflection system, or separate binding generator is
used. Additions are made by editing `ScriptRuntime.h/.cpp` and, for editor
discoverability, `LuaCodeEditor.cpp`.

## Binding lifecycle

For each attached and enabled script, `ScriptRuntime::Start()` creates a new Lua
state:

```cpp
instance.state = luaL_newstate();
```

It calls `RegisterApi(instance.state)`, loads the source, and calls
`lua_pcall` for the chunk and lifecycle callbacks.

At Play stop, `ScriptRuntime::Stop()` closes every Lua state:

```cpp
lua_close(instance.state);
```

The Lua API is therefore state-local. Registering a function in one script's
state does not require registration in every C++ object, but `Start()` does call
`RegisterApi` separately for every attached script.

## C closure architecture

Existing C functions use this shape:

```cpp
int FunctionName(lua_State* state);
```

Before registration, the runtime installs a light-userdata pointer as a closure
upvalue:

```cpp
void PushRuntimeFunction(
    lua_State* state,
    ScriptRuntime* runtime,
    lua_CFunction function) {
    lua_pushlightuserdata(state, runtime);
    lua_pushcclosure(state, function, 1);
}
```

The closure upvalue can be recovered with:

```cpp
ScriptRuntime* ScriptRuntime::FromLua(lua_State* state) {
    return static_cast<ScriptRuntime*>(
        lua_touserdata(state, UpvalueIndex(1)));
}
```

This is the actual mechanism used by `game`, `input`, and `print`.

## Lua stack arguments

Lua arguments occupy positive stack indices:

| Argument | Lua stack index |
|---:|---:|
| 1 | `lua` stack index 1 |
| 2 | index 2 |
| 3 | index 3 |

Use `lua_isnumber`, `lua_isstring`, or `lua_isboolean` before reading values.
`lua_tonumber`, `lua_tostring`, and `lua_toboolean` convert or return values
after type checks.

The existing finite-number helper pattern is:

```cpp
bool ReadFiniteNumber(
    lua_State* state,
    int index,
    float& value) {
    if (!lua_isnumber(state, index)) return false;

    const lua_Number number = lua_tonumber(state, index);
    if (!std::isfinite(number)) return false;

    value = static_cast<float>(number);
    return std::isfinite(value);
}
```

## Lua return values

A C function pushes return values onto the Lua stack and returns the number of
values pushed.

```cpp
lua_pushnumber(state, 42.0);
return 1;
```

Multiple returns use the order in which values are pushed:

```cpp
lua_pushnumber(state, x);
lua_pushnumber(state, y);
lua_pushnumber(state, z);
return 3;
```

Functions with no return value push nothing and return `0`.

## Error handling

For argument or state errors, call `luaL_error` and return its result:

```cpp
return luaL_error(state, "engine.my_function expects one finite number");
```

`luaL_error` raises a Lua error. Do not report the error only through C++ and
continue silently.

## Registering globals and tables

Register a global by pushing a closure and setting it as a global:

```cpp
PushRuntimeFunction(state, this, MyFunction);
lua_setglobal(state, "my_function");
```

Register a table namespace by creating a table, registering fields, and setting
the table as a global:

```cpp
lua_newtable(state);
PushRuntimeFunction(state, this, MyFunction);
lua_setfield(state, -2, "my_function");
lua_setglobal(state, "engine");
```

All registration belongs in `ScriptRuntime::RegisterApi`, following the existing
`print`, `game`, and `input` registrations.

## Complete tutorial: `engine.clamp`

This example adds a global `engine.clamp(value, minimum, maximum)` function.
It validates types and finite values, reports invalid arguments, and returns one
number.

### 1. Add the C function declaration

Add a private declaration to
[ScriptRuntime.h](../../Engine/Scripting/ScriptRuntime.h):

```cpp
static int Clamp(lua_State* state);
```

`Clamp` is private static because it does not need access to `ScriptRuntime`
members. It still receives a Lua state.

### 2. Add required includes

`ScriptRuntime.cpp` already includes `<algorithm>`, `<cmath>`, and Lua headers.
These are sufficient for `Clamp`.

### 3. Implement the C function

Add this in `Engine/Scripting/ScriptRuntime.cpp`:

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

This implementation follows the existing `ReadFiniteNumber` pattern.

### 4. Register the table

Add this near `RegisterApi`:

```cpp
lua_newtable(state);
PushRuntimeFunction(state, this, Clamp);
lua_setfield(state, -2, "clamp");
lua_setglobal(state, "engine");
```

No duplicate table registration is allowed. If another API is added later,
create `engine` once and attach all engine functions to the same table.

The following Lua call uses the example:

```lua
function update(dt)
    local speed = engine.clamp(12, 0, 10)
    print(speed)
end
```

Expected behavior: the script prints `10`.

### 5. Test invalid arguments

Add a runtime test next to the existing runtime checks in
`Tests/SceneSerializerTests.cpp`:

```cpp
scriptedObject.script.source =
    "function start()\n"
    "    print(engine.clamp(12, 0, 10))\n"
    "end\n";

if (!Check(runtime.Start(error), error.c_str())) return 1;
if (!Check(scriptLogs.back() == "10",
        "engine.clamp did not return the clamped value.")) return 1;
```

This test assumes `engine.clamp` is implemented and registered.

## Custom math function

For a no-context math operation, a table function is sufficient:

```cpp
int ScriptRuntime::DistanceSquared(lua_State* state) {
    float x1 = 0.0f;
    float y1 = 0.0f;
    float z1 = 0.0f;
    float x2 = 0.0f;
    float y2 = 0.0f;
    float z2 = 0.0f;

    if (!ReadFiniteNumber(state, 1, x1) ||
        !ReadFiniteNumber(state, 2, y1) ||
        !ReadFiniteNumber(state, 3, z1) ||
        !ReadFiniteNumber(state, 4, x2) ||
        !ReadFiniteNumber(state, 5, y2) ||
        !ReadFiniteNumber(state, 6, z2)) {
        return luaL_error(
            state,
            "engine.distance_squared expects six finite numbers");
    }

    const float dx = x2 - x1;
    const float dy = y2 - y1;
    const float dz = z2 - z1;
    lua_pushnumber(state, dx * dx + dy * dy + dz * dz);
    return 1;
}
```

Lua usage:

```lua
local distanceSquared =
    engine.distance_squared(0, 0, 0, 3, 4, 0)
print(distanceSquared)
```

Expected behavior: `25`.

## Custom input function

Input functions must recover `ScriptRuntime*` through the closure:

```cpp
int ScriptRuntime::IsAnyMovementKeyDown(lua_State* state) {
    ScriptRuntime* runtime = FromLua(state);
    if (runtime == nullptr) {
        return luaL_error(state, "movement API is unavailable");
    }

    const bool down =
        (runtime->m_keyDown && runtime->m_keyDown("W")) ||
        (runtime->m_keyDown && runtime->m_keyDown("A")) ||
        (runtime->m_keyDown && runtime->m_keyDown("S")) ||
        (runtime->m_keyDown && runtime->m_keyDown("D"));

    lua_pushboolean(state, down);
    return 1;
}
```

Register it under `input`:

```cpp
lua_newtable(state);
PushRuntimeFunction(state, this, IsKeyDown);
lua_setfield(state, -2, "is_down");
PushRuntimeFunction(state, this, WasKeyPressed);
lua_setfield(state, -2, "was_pressed");
PushRuntimeFunction(state, this, IsAnyMovementKeyDown);
lua_setfield(state, -2, "is_moving");
lua_setglobal(state, "input");
```

Lua usage:

```lua
if input.is_moving() then
    print("movement key held")
end
```

## Custom transform function

Transform functions should use `CurrentObject`:

```cpp
int ScriptRuntime::MoveUp(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "script object no longer exists");
    }

    float amount = 0.0f;
    if (!ReadFiniteNumber(state, 1, amount)) {
        return luaL_error(
            state,
            "game.move_up expects one finite number");
    }

    object->transform.position.y += amount;
    return 0;
}
```

Register as `game.move_up`:

```cpp
lua_newtable(state);
PushRuntimeFunction(state, this, GetPosition);
lua_setfield(state, -2, "get_position");
PushRuntimeFunction(state, this, SetPosition);
lua_setfield(state, -2, "set_position");
PushRuntimeFunction(state, this, Translate);
lua_setfield(state, -2, "translate");
PushRuntimeFunction(state, this, MoveUp);
lua_setfield(state, -2, "move_up");
/* Register the existing rotation and scale functions here. */
lua_setglobal(state, "game");
```

Lua usage:

```lua
game.move_up(2)
```

This changes only the Lua instance's current `GameObject`.

## Custom game-object function

A useful object-name API could return the object name, but this engine's Lua
binding uses C++ state and a name field. A complete implementation is:

```cpp
int ScriptRuntime::GetObjectName(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "script object no longer exists");
    }

    lua_pushstring(state, object->name.c_str());
    return 1;
}
```

Register it as:

```cpp
PushRuntimeFunction(state, this, GetObjectName);
lua_setfield(state, -2, "get_object_name");
```

Lua usage:

```lua
print(game.get_object_name())
```

This is read-only. The runtime does not expose `GameObject*` userdata to Lua.

## Custom component function

Component access requires direct C++ data access and explicit fields in
`GameObject`.

For example, a read-only collider-trigger query:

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

Register under a component namespace:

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

The function should be documented as `game`-instance-scoped. It does not create
and return a persistent C++ component object.

## Exposing C++ objects

The current engine does not expose C++ objects as Lua userdata or metatables.
There is no existing:

- `__index` metatable
- `lua_newuserdata` game-object wrapper
- Property getter/setter system
- Enum registration helper
- Component registry
- Userdata lifetime manager

The existing mechanism is intentionally table/function based:

```text
Lua table -> C closure -> ScriptRuntime -> Scene/GameObject
```

Implementing Lua object userdata would require:

1. Allocating userdata for a stable C++ reference.
2. Defining metatable names and `__gc` behavior.
3. Registering method closures.
4. Validating userdata type.
5. Handling object deletion and `ID` reuse.
6. Updating thread-safe scene access rules.

Do not assume such an API already exists.

## Exposing properties and constants

The engine currently exposes properties only as C++ getters/setters, for example
`game.get_position` and `game.set_position`.

To expose a constant:

```cpp
lua_pushinteger(state, 15);
lua_setfield(state, -2, "ROTATION_SNAP");
```

To expose an enum, use named integer or string constants explicitly. For example:

```cpp
lua_pushstring(state, "Cube");
lua_setfield(state, -2, "OBJECT_CUBE");
```

Do not expose C++ enum storage addresses or references directly.

## Integration with script lifecycle

Any binding registered in `RegisterApi` is available during:

- Chunk loading
- Top-level Lua initialization
- `start()`
- `update(dt)`

The binding should only access the current scene object during lifecycle callback
execution. `CurrentObject` uses `m_currentObjectId`, set in `CallLifecycle`.

Outside `start` or `update`, use of `CurrentObject` may not point to a valid
script object.

## Script reloading

The Lua runtime does not hot-reload C++ bindings or existing Lua states.

After editing C++:

1. Rebuild the executable.
2. Restart Play mode or restart the application.
3. Start Play again to create new Lua states.

After editing a file-backed Lua script:

1. Use **Reload** to read disk into the editor.
2. Save or apply changes as required.
3. Stop and Play again to create fresh Lua states.

Embedded scene scripts require the source to be applied, saved, and Play restarted.

## Thread safety and lifetime

Lua callbacks execute on the application's main thread in `ScriptRuntime::Update`
or `ScriptRuntime::Start`.

No Lua worker threads are created. C++ bindings must not hold Lua stack positions
or `lua_State*` pointers outside callback execution.

Runtime closures hold a pointer to `ScriptRuntime`. That object must remain alive
longer than all Lua states. `ScriptRuntime::Stop()` closes states before the
runtime destructor completes.

Object pointers obtained with `CurrentObject` are valid only inside a callback
and must not be stored as C++ userdata or Lua references.

## Editor discoverability

After implementing a function, add an entry to `LuaCodeEditor::ApiEntries`.

The entry has:

```cpp
struct LuaApiEntry {
    std::string label;
    std::string signature;
    std::string description;
};
```

Also update `LuaCodeEditor::CompletionCandidates` if the function needs context-
specific completion beyond existing table logic.

## Testing a binding

Use the existing runtime test pattern:

1. Construct `Scene`.
2. Attach an enabled script.
3. Construct `ScriptRuntime` with input callbacks and log callbacks.
4. Call `Start(error)`.
5. Call `Update(dt, error)`.
6. Verify scene state or output.

Example:

```cpp
Engine::Scene scene("Lua API test");
Engine::GameObject& object =
    scene.CreateObject(Engine::ObjectType::Empty, "Test");
object.hasScript = true;
object.script.source =
    "function start()\n"
    "    game.move_up(2)\n"
    "end\n";

Engine::ScriptRuntime runtime(
    scene,
    [](const std::string&) { return false; },
    [](const std::string&) { return false; });

std::string error;
if (!runtime.Start(error)) {
    // Surface error.
}
```

## Developer checklist

- Add the C function declaration.
- Implement argument validation.
- Recover `ScriptRuntime*` only for runtime/input/log access.
- Use `CurrentObject` for object APIs.
- Register in `RegisterApi` once per state.
- Return exact Lua return counts.
- Use `luaL_error` for invalid arguments.
- Add API entries and completions.
- Add positive and negative runtime tests.
- Document global, table, object, or component scope.
