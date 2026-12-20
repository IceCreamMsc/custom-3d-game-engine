# Engine architecture

```mermaid
flowchart TD
    A[main] --> B[Application]
    B --> C[Scene]
    B --> D[SceneSerializer]
    B --> E[ScriptRuntime]
    B --> F[LuaScriptWorkspace]
    B --> G[ImGui editor]
    B --> H[Raylib viewport]
    E --> C
    D --> C
    F --> B
```

## Executable entry point

`Source/main.cpp` constructs `Application` and calls `Run()`.

## Core ownership

| Owner | Owns |
|---|---|
| `Application` | Scene, selected ID, scene path, code font, frame/editor state |
| `Scene` | `GameObject` vector |
| `LuaScriptWorkspace` | Open Lua documents |
| `LuaScriptDocument` | `LuaCodeEditor` |
| `ScriptRuntime` | One Lua state per enabled script |

## Frame responsibilities

The main frame loop updates Lua, begins Raylib drawing, invokes rlImGui, renders
menus and panels, draws the 3D texture, and presents the frame.

There is no multithreaded engine scheduler.
