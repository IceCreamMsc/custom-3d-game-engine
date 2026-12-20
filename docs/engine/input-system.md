# Input System

## Editor input

The application uses Raylib key and mouse APIs and ImGui mouse state for:

- Viewport orbit, pan, and zoom.
- Gizmo dragging.
- Object picking.
- Transform shortcuts.
- Scene save.
- Play-mode Lua input.

## Lua input

Lua receives two functions:

- `input.is_down(key)`
- `input.was_pressed(key)`

Supported names are case-sensitive strings:

`W`, `A`, `S`, `D`, `SPACE`, `SHIFT`, `CTRL`, `UP`, `DOWN`, `LEFT`, `RIGHT`,
`ENTER`, `ESCAPE`.

Unknown names return false.
