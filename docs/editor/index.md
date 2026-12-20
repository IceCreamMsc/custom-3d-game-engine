# Editor overview

The engine opens one resizable Raylib window. Dear ImGui is used for menus,
panels, viewport controls, and the Lua editor.

## Main regions

| Region | Purpose |
|---|---|
| Menu bar | Scene, View, Create, Window, and Help |
| Toolbar | Snapping, gizmo mode, view mode, Play/Pause/Stop |
| Outliner | Scene and object hierarchy |
| Center workspace | Scene tab or Lua Script tab |
| Inspector | Selected object's properties and components |
| Bottom panel | Content Browser, Console, Output Log, and Problems |
| Status bar | Current status and unsaved-change indicator |

## Frame flow

The application updates scripts, begins Raylib drawing, invokes rlImGui, renders
the main window and panels, draws the 3D render texture, and ends the frame.

The Lua Script tab is implemented inside the same application window. It is not
a separate OS process.
