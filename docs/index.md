# Custom 3D Game Engine Documentation

Custom 3D Game Engine is a C++20 desktop editor built with Raylib, Dear ImGui,
rlImGui, nlohmann/json, and Lua 5.4. It combines a scene editor, 3D viewport,
content browser, script workspace, and Lua runtime.

## What works today

- Create Empty, Cube, Sphere, and Plane scene objects.
- Rename objects, edit transforms, duplicate objects, and delete objects.
- Add Mesh Renderer, Camera, Light, Rigid Body, and Collider components.
- Configure component properties in the Inspector.
- Orbit, pan, and zoom the editor camera; switch transform tools.
- Draw mesh primitives, editor grid, transform gizmos, collider guides, and light guides.
- Create, open, save, reload, rename, and attach `.lua` scripts.
- Run `start()` and `update(dt)` Lua callbacks in Play mode.
- Manipulate the attached object and read held or newly pressed input keys.
- Save and load scene JSON versions 1, 2, and 3.
- Browse project folders, create folders and scenes, and import regular files.
- Resize and save the Outliner, Inspector, bottom panel, theme, and layout preferences.

## Current limitations

- No general physics simulation is implemented.
- Scene cameras do not replace the editor viewport camera.
- Lighting and shadows are represented as settings and guides, but are not applied to materials.
- Audio has no subsystem.
- Undo/redo, cut/copy/paste, project creation, profiler, asset import beyond file copying, and runtime packaging are not implemented.
- The implemented rigid body and collider components are scene data and visual guides, not active simulation components.
- External script paths are stored in scenes and read from the project at runtime.

## Quick start

1. Install MSYS2 MinGW64 and CMake.
2. Configure and build with the commands in [Building](getting-started/building.md).
3. Run `Builds\GameEngine.exe`.
4. Create or open a scene.
5. Add a Cube and attach a Lua script.
6. Press Play to run the script.

## Learning paths

### Beginner

[Installation](getting-started/installation.md) ->
[Requirements](getting-started/requirements.md) ->
[Your first scene](getting-started/first-scene.md) ->
[Editor overview](editor/overview.md) ->
[Lua basics](scripting/lua-basics.md)

### Intermediate

[Objects](engine/objects.md) ->
[Components](engine/components.md) ->
[Transforms](engine/transforms.md) ->
[Lua lifecycle](scripting/lifecycle.md) ->
[Lua API reference](api-reference/lua/index.md)

### Advanced developer

[Architecture](development/architecture.md) ->
[Project structure](development/project-structure.md) ->
[Adding components](development/adding-components.md) ->
[Serialization integration](development/serialization-integration.md) ->
[Lua C++ binding](customization/custom-scripting-api.md)

## Documentation map

### Getting started

- [Installation](getting-started/installation.md)
- [Requirements](getting-started/requirements.md)
- [Building](getting-started/building.md)
- [First project](getting-started/first-project.md)
- [First scene](getting-started/first-scene.md)

### Editor

- [Overview](editor/overview.md)
- [Viewport](editor/viewport.md)
- [Hierarchy](editor/hierarchy.md)
- [Inspector](editor/inspector.md)
- [Project browser](editor/project-browser.md)
- [Toolbar](editor/toolbar.md)
- [Keyboard shortcuts](editor/keyboard-shortcuts.md)
- [Scene management](editor/scene-management.md)
- [Play mode](editor/play-mode.md)

### Engine

- [Architecture](engine/architecture.md)
- [Rendering](engine/rendering.md)
- [Cameras](engine/cameras.md)
- [Lighting](engine/lighting.md)
- [Materials](engine/materials.md)
- [Objects](engine/objects.md)
- [Components](engine/components.md)
- [Transforms](engine/transforms.md)
- [Resources](engine/resources.md)
- [Serialization](engine/serialization.md)
- [Input system](engine/input-system.md)
- [Physics](engine/physics.md)
- [Audio](engine/audio.md)

### Scripting

- [Lua overview](scripting/overview.md)
- [Extending the Lua API](scripting/extending-lua-api.md)
- [Lua basics](scripting/lua-basics.md)
- [Lua syntax](scripting/syntax.md)
- [Lifecycle](scripting/lifecycle.md)
- [Lua API reference](api-reference/lua/index.md)
- [Object API](scripting/objects.md)
- [Component data](scripting/components.md)
- [Input](scripting/input.md)
- [Events](scripting/events.md)
- [Examples](scripting/examples.md)
- [Debugging](scripting/debugging.md)

### Customization

- [Overview](customization/overview.md)
- [Themes](customization/editor-themes.md)
- [Layout](customization/editor-layout.md)
- [Inspector customization](customization/inspector-customization.md)
- [Custom panels](customization/custom-panels.md)
- [Custom tools](customization/custom-tools.md)
- [Custom components](customization/custom-components.md)
- [Custom scripting API](customization/custom-scripting-api.md)
- [Configuration](customization/configuration.md)

### Development

- [Architecture](development/architecture.md)
- [Project structure](development/project-structure.md)
- [Coding conventions](development/coding-conventions.md)
- [Adding systems](development/adding-systems.md)
- [Adding components](development/adding-components.md)
- [Registering components](development/registering-components.md)
- [Serialization integration](development/serialization-integration.md)
- [Rendering integration](development/rendering-integration.md)
- [Editor integration](development/editor-integration.md)
- [Debugging](development/debugging.md)
- [Testing](development/testing.md)
- [Building](development/building.md)

### API reference

- [C++ API](api-reference/cpp/index.md)
- [Lua API](api-reference/lua/index.md)
- [Classes](api-reference/classes/index.md)
- [Functions](api-reference/functions/index.md)

### Troubleshooting and contribution

- [Common errors](troubleshooting/common-errors.md)
- [Build errors](troubleshooting/build-errors.md)
- [Runtime errors](troubleshooting/runtime-errors.md)
- [Scripting errors](troubleshooting/scripting-errors.md)
- [FAQ](troubleshooting/faq.md)
- [Contributing](contributing/contributing.md)
- [Code style](contributing/code-style.md)
- [Pull requests](contributing/pull-requests.md)
