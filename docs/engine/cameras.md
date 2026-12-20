# Cameras

## Camera component

`CameraComponent` fields:

| Field | Default | Meaning |
|---|---:|---|
| `enabled` | true | Component active state |
| `primary` | false | Marks the preferred scene camera |
| `fieldOfView` | 60 | Degrees; valid range 1 to 179 |
| `nearClip` | 0.1 | Near clipping distance |
| `farClip` | 1000 | Far clipping distance |

Only one primary camera is enforced by the editor when a checkbox is selected.

## Editor camera

The viewport uses a separate `Camera3D`:

- Position: `(8, 6, 8)`
- Target: `(0, 0, 0)`
- Perspective FOV: 45 degrees
- Initial projection: perspective

The viewport may be switched to orthographic projection in the UI.

## Limitation

Camera components are serialized and editable but do not control viewport
rendering or provide a game-camera view.
