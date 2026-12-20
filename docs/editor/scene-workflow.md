# Scene and viewport workflow

## Scene View controls

| Action | Behavior |
|---|---|
| Right mouse drag | Orbit |
| Middle mouse drag | Pan |
| Shift + middle mouse | Pan |
| Alt + left mouse | Orbit |
| Mouse wheel | Zoom |
| WASD | Move editor camera |
| Shift + WASD | Faster movement |
| F | Focus selected object |
| Q | Select mode |
| E | Rotate mode |
| R | Scale mode |

## Selecting objects

Left-click a primitive in the Scene View or select its row in the Outliner.
Object picking uses a Ray screen ray and nearest hit distance.

## Gizmos

- Red: X
- Green: Y
- Blue: Z

Translate changes position. Rotate changes rotation in degrees. Scale changes
per-axis scale with a minimum of `0.01`.

## Viewport guides

The viewport draws an editor grid, empty-object axes, transform gizmos,
collider wires, and light markers/range circles. It does not apply lights or
shadows to scene materials.
