# Scene Viewport

The viewport is a Raylib render texture displayed inside ImGui.

## Camera controls

| Action | Result |
|---|---|
| Hold right mouse and drag | Orbit |
| Hold middle mouse and drag | Pan |
| Shift + middle mouse drag | Pan |
| Alt + left mouse drag | Orbit |
| Mouse wheel | Zoom |
| WASD | Move the editor camera on the horizontal plane |
| Shift + WASD | Move at a faster multiplier |
| F | Focus the selected object |

Right-drag uses cursor capture. Releasing the right mouse button restores the cursor.
Without a drag, right-release over an object opens the object context menu.

## Selection

Left-click a primitive or object in the viewport to select it. Clicking the
selected object's gizmo arm can start a transform drag instead.

## Gizmos

| Key/tool | Mode |
|---|---|
| Q | Select mode |
| E | Rotate |
| R | Scale |
| Toolbar Translate | Move |

Axes are red for X, green for Y, and blue for Z. Grid and angle snapping are
toolbar options.

## Guides

When a selected object has an enabled Collider, the viewport draws collider wires.
When it has an enabled Light, the viewport draws a light marker and range circles
for point and spot lights.
