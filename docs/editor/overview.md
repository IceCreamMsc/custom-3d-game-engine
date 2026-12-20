# Editor Overview

The editor is a full-window Dear ImGui interface hosted inside a Raylib window.
The main window is titled `GameEngine` and uses a resizable layout.

## Main regions

| Region | Purpose |
|---|---|
| Menu bar | Scene, view, create, window, and help commands |
| Toolbar | Snapping, transform tools, Play/Pause/Stop |
| World Outliner | Scene and object hierarchy |
| Scene View | 3D rendering, object picking, and gizmos |
| Inspector | Properties of the selected object and components |
| Bottom panel | Project browser, Console, Output Log, and Problems |
| Status bar | Current status and unsaved-change indicator |
| Lua Script Editor | Separate `LuaScriptEditor.exe` OS window |

## Frame flow

For each Raylib frame, the application:

1. Updates the optional Lua runtime.
2. Begins Raylib drawing.
3. Starts rlImGui.
4. Draws menu and dock-like panel layout.
5. Draws the 3D render texture and ImGui image.
6. Ends rlImGui and Raylib drawing.

The editor layout is not a retained ImGui docking system; panel arrangement is
implemented with manual splitters and child windows.
