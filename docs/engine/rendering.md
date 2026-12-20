# Rendering and cameras

## Rendering stack

- Raylib creates the window and 3D render texture.
- Raylib draws primitives and editor guides.
- rlImGui bridges Raylib and Dear ImGui.
- Dear ImGui draws editor panels and controls.

## Viewport pipeline

```mermaid
flowchart TD
    A[Begin Raylib frame] --> B[Begin rlImGui]
    B --> C[Draw editor panels]
    C --> D[Render 3D texture]
    D --> E[Draw grid, objects, gizmos]
    E --> F[Display texture in ImGui]
    F --> G[End rlImGui]
    G --> H[Present Raylib frame]
```

## Primitive rendering

| Object type | Rendering |
|---|---|
| Empty | Axis and wire sphere |
| Cube | Raylib cube |
| Sphere | Raylib sphere |
| Plane | Raylib plane |

Wireframe mode is an editor toggle. Mesh tint, shadow flags, lights, and cameras
are not currently incorporated into a material/shadow pipeline.

## Editor camera

The initial camera is perspective, positioned at `(8, 6, 8)`, aimed at `(0, 0, 0)`,
with a 45-degree FOV.

`CameraComponent` settings are data, not the active viewport camera.
