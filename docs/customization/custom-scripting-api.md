# Custom Lua APIs

The complete implementation guide is
[Extending the Lua API](../scripting/extending-lua-api.md).

Custom Lua globals are registered in `ScriptRuntime::RegisterApi`.

## C++ function shape

```cpp
int MyFunction(lua_State* state);
```

Create a runtime upvalue and set the global:

```cpp
PushRuntimeFunction(state, this, MyFunction);
lua_setglobal(state, "my_engine_function");
```

Or use a table:

```cpp
lua_newtable(state);
PushRuntimeFunction(state, this, MyFunction);
lua_setfield(state, -2, "my_function");
lua_setglobal(state, "engine");
```

## Error handling

Use `luaL_error` for invalid arguments and return the number of Lua return values.

The API should update `LuaCodeEditor` completion entries and API-reference entries
for editor discoverability.
