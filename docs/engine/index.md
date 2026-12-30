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

`Application::Run()` delegates to focused private helpers:

| Helper | Responsibility |
|---|---|
| `InitializeFrameState()` | Camera setup from the primary scene camera |
| `EnterPlayModeInternal()` | Scene backup, ScriptRuntime start, play-mode state |
| `ExitPlayModeInternal()` | ScriptRuntime stop, scene restore |
| `RenderMenuBar()` | File, Edit, Tools, Window menus |
| `RenderPopups()` | Object context menu, rename dialogs |
| `RenderWorkspaceHeader()` | Toolbar play/stop controls |
| `RenderToolbar()` | Save, Undo, Redo, gizmo buttons |
| `RenderCenterWorkspace()` | Scene view / Lua script editor tabs |
| `RenderRightColumn()` | Outliner and inspector panels |
| `RenderBottomPanel()` | Asset browser and log panel |

There is no multithreaded engine scheduler.
