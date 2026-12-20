# Rendering

## Technologies

Rendering uses:

- Raylib for windowing, drawing, cameras, primitives, and render textures.
- OpenGL mode through Raylib.
- rlImGui for ImGui integration.
- Dear ImGui for editor panels.

## Viewport rendering

The application creates a 1280 x 720 initial render texture and resizes it to
the viewport child size.

Each frame it:

1. Clears the texture.
2. Begins a Raylib 3D mode.
3. Draws the grid.
4. Draws each scene object.
5. Draws selected transform gizmos.
6. Ends 3D mode and texture mode.
7. Displays the texture through rlImGui.

## Object drawing

- Cube: solid or wireframe cube.
- Sphere: solid or wireframe sphere.
- Plane: Raylib plane.
- Empty: wire axes and a small wire sphere.

Mesh tint and shadow flags are stored but do not change the current rendering
pipeline. Scene cameras do not replace the editor camera.
