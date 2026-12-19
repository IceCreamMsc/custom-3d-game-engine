# Custom 3D Game Engine

A C++20 desktop game engine editor built with Raylib and Dear ImGui.

## Current milestone

Milestone 4 — Core scene components and Lua gameplay scripts:
- Create empty objects, cubes, spheres, and planes from the Create menu or World Outliner
- Select, rename, change the primitive type, edit transforms, and delete objects
- Add and edit Mesh Renderer, Camera, Light, Rigid Body, and Collider components in the Inspector
- Attach Lua 5.4 scripts to objects, edit source in the Script Editor, and run/pause/stop scene scripts
- Use script `start()` and `update(dt)` lifecycle functions with transform and keyboard input APIs
- Configure renderer tint/shadow flags, camera projection clipping, directional/point/spot light settings,
  rigid body mass and damping, and box/sphere/capsule collider dimensions and trigger state
- Inspect selected collider bounds and light range in the scene view
- Save and open versioned JSON scene files from the File menu; `Ctrl+S` saves the current scene
- Orbit the editor camera by holding right or middle mouse and dragging; Alt+left mouse also orbits
- Pan with Shift+middle mouse; zoom with the mouse wheel
- Move the editor camera with `WASD`; hold `Shift` to move faster
- Focus the selected object by pressing `F`
- Switch shaded/wireframe rendering and use the JetBrains Mono interface font
- Select objects by clicking them in the viewport; switch transform tools with `E` (rotate) and `R` (scale), or use the toolbar
- Drag the red, green, or blue gizmo axis to transform the selected object
- Right-click an object for its context menu; right-drag still orbits the camera
- Browse the project with a folder tree, breadcrumbs, back/forward navigation, search, folder creation, and scene creation; double-click `.scene.json` files to open them
- Right-drag captures the cursor for uninterrupted orbiting and releases it on mouse-up

Scene files are saved under `Assets/Scenes/` by default. Use **Save Scene As...** or
**Open Scene...** to choose a project-relative or absolute file path. Scene documents
save as JSON version 2; version 1 scenes remain loadable.

Component settings and Lua source are saved in the scene. The current viewport uses
mesh tint and draws collider/light guides, but the engine does not yet run physics
simulation, apply lights or shadows to materials, render through scene cameras, or package
a standalone game. Undo/redo, asset importing, and runtime packaging are planned
follow-up milestones; their editor controls are not active yet.

Lua scripts are stored inline with scene objects. Available APIs:

```lua
function start()
    game.set_position(0, 1, 0)
end

function update(dt)
    if input.is_down("W") then
        game.translate(0, 0, -5 * dt)
    end
    if input.was_pressed("SPACE") then
        local x, y, z = game.get_rotation()
        game.set_rotation(x, y + 15, z)
    end
end
```

`game` provides `get_position`, `set_position`, `translate`, `get_rotation`,
`set_rotation`, `get_scale`, and `set_scale`. `input` provides `is_down(key)` and
`was_pressed(key)` for W/A/S/D, Space, Shift, Ctrl, arrows, Enter, and Escape.
Lua's filesystem, OS, module-loading, and debug libraries are not exposed, and script
callbacks have an instruction budget. Stop restores the editor scene to its pre-play
state; script changes made during play are not saved.

## Build

MSYS2 MinGW64 (Windows):

```powershell
$env:PATH='C:\msys64\mingw64\bin;C:\msys64\usr\bin;'+$env:PATH
cmake -S . -B build -G Ninja -DCMAKE_MAKE_PROGRAM='C:/msys64/mingw64/bin/ninja.exe' -DCMAKE_CXX_COMPILER='C:/msys64/mingw64/bin/g++.exe' -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 4
```

Run:

```powershell
.\Builds\GameEngine.exe
```

Dependencies are fetched automatically by CMake: Raylib, Dear ImGui, rlImGui, and nlohmann/json.
