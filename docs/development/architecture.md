# Developer Architecture

The repository is a monolithic C++ executable with focused classes for scenes,
serialization, Lua runtime, script workspace, and editor preferences.

```mermaid
flowchart TD
    Main[Source/main.cpp] --> App[Application]
    App --> Scene
    App --> Serializer
    App --> Runtime
    App --> Workspace
    Workspace --> CodeEditor
    Runtime --> Scene
    Serializer --> Scene
```

## Ownership

`Application` owns `Scene` and a code font pointer. Its `Run()` frame loop owns
most editor state as local variables.

`LuaScriptWorkspace` owns open script documents. `ScriptRuntime` owns Lua states.

## Threading

No application or engine threads are created in the source. Updates occur in the
single main frame loop.
