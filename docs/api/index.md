# API reference

The API reference is split between Lua and C++ source APIs.

## Lua

Lua scripts can use:

- `game` transform methods
- `input` keyboard methods
- `print`
- Lifecycle functions `start()` and `update(dt)`

See [Lua API](/api/lua).

## C++

The primary public classes are:

- `Engine::Application`
- `Engine::Scene`
- `Engine::SceneSerializer`
- `Engine::ScriptRuntime`
- `Engine::EditorUI::LuaScriptWorkspace`
- `Engine::EditorUI::LuaCodeEditor`

See [C++ classes](/api/cpp-classes).
