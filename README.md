<div align="center">

# 🎮 Custom 3D Game Engine

**Build, edit and script 3D scenes in a C++20 desktop editor.**

![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Raylib](https://img.shields.io/badge/Raylib-5.5-000000?style=for-the-badge)
![Dear ImGui](https://img.shields.io/badge/Dear-ImGui-5C4EE5?style=for-the-badge)
![Lua](https://img.shields.io/badge/Lua-5.4-2C2D72?style=for-the-badge&logo=lua&logoColor=white)
![Windows](https://img.shields.io/badge/Windows-MinGW64-0078D6?style=for-the-badge&logo=windows&logoColor=white)

[Quick start](#-quick-start) · [Controls](#-controls) · [Lua scripting](#-lua-scripting) · [Documentation](#-documentation) · [API reference](docs/api/index.md)

<img src="docs/assets/editor.png" alt="Editor window with Scene View, Explorer, Properties and Content Browser" width="100%">

</div>

## ✨ Features

| | |
|---|---|
| 🧊 **Scene editing** | Create, select, rename and delete empties, cubes, spheres and planes |
| 🎯 **Transform gizmos** | Drag the red, green or blue axis, or type values in Properties |
| 🧩 **Components** | Mesh Renderer, Camera, Light, Rigid Body and Collider |
| 📜 **Lua gameplay** | Attach scripts, edit them in the built-in editor, then Play, Pause or Stop |
| 🗂️ **Project browser** | Folder tree, search, breadcrumbs, scene and folder creation |
| 💾 **Scene files** | Versioned JSON scenes (version 2, version 1 still loads) |
| 🎨 **Themes and layout** | Dark and light palettes, custom accent, saved panel layout |
| 🔍 **View modes** | Shaded or wireframe, with collider bounds and light range guides |

## 🚀 Quick start

**1. Install the toolchain** from an [MSYS2](https://www.msys2.org/) MinGW64 shell:

```sh
pacman -S --needed mingw-w64-x86_64-toolchain mingw-w64-x86_64-cmake mingw-w64-x86_64-ninja
```

**2. Clone and build** in PowerShell:

```powershell
git clone https://github.com/IceCreamMsc/custom-3d-game-engine.git
cd custom-3d-game-engine
$env:PATH='C:\msys64\mingw64\bin;C:\msys64\usr\bin;'+$env:PATH
cmake -S . -B build -G Ninja -DCMAKE_MAKE_PROGRAM='C:/msys64/mingw64/bin/ninja.exe' -DCMAKE_CXX_COMPILER='C:/msys64/mingw64/bin/g++.exe' -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 4
```

After cloning you can also just double-click `build.bat`, which configures and builds in one step.

**3. Run** the launcher (or double-click it in Explorer):

```powershell
.\Builds\GameEngineLauncher.exe
```

The launcher creates scenes, lists recent ones and opens the editor. `Builds\GameEngine.exe` still
starts the editor directly when run from the repository root, and accepts a scene file path as its
first argument.

**4. Test** (optional):

```powershell
ctest --test-dir build --output-on-failure
```

CMake downloads Raylib, Dear ImGui, rlImGui, ImGuiColorTextEdit, nlohmann/json and Lua.
The MinGW build links the GCC and C++ runtimes statically. More detail:
[Installation](docs/getting-started/installation.md) · [Build and run](docs/getting-started/building.md).

## 🧭 Controls

| Action | Input |
|---|---|
| Orbit camera | Right drag, middle drag, or `Alt` + left drag |
| Pan camera | `Shift` + middle drag |
| Zoom | Mouse wheel |
| Move camera | `W` `A` `S` `D` (hold `Shift` to go faster) |
| Focus selected object | `F` |
| Select / Rotate / Scale | `Q` / `E` / `R` |
| Rename object | `F2` |
| Save scene or script | `Ctrl` + `S` |
| Lua completion | `Ctrl` + `Space` |

Right-click an object for its context menu. Full list: [Keyboard shortcuts](docs/editor/shortcuts.md).

Use **View → Save Layout** to keep panel sizes and theme, and **View → Reset Layout** to restore
them. Preferences are stored in `%APPDATA%\Custom3DGameEngine\editor-settings.json`.

## 📜 Lua scripting

Scripts use two lifecycle functions, `start()` and `update(dt)`:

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

| Table | Functions |
|---|---|
| `game` | `get_position` `set_position` `translate` `get_rotation` `set_rotation` `get_scale` `set_scale` |
| `input` | `is_down` `was_pressed` `was_released` |
| `object` | Object properties, see [Game and input API](docs/scripting/api.md) |
| global | `print` writes to the Console and Output Log |

> [!WARNING]
> Parts of the API documentation are ahead of the code:
> - `new_vector3` and `vector4` are not registered.
> - `object.find_object` needs an ID; calling it without one raises an error.
> - `object.get_script()` returns two values (`enabled`, `sourcePath`), not a table.
> - Several `object` property functions (for example mass, friction, layer and visibility)
>   are placeholders: setters do nothing and getters return fixed values.

Filesystem, OS, module loading and debug libraries are not exposed, and each callback has an
instruction budget. **Stop** restores the scene to its pre-play state.

## 📚 Documentation

Start at the [documentation home](docs/index.md).

### API reference

| Page | Covers |
|---|---|
| [API overview](docs/api/index.md) | Where the Lua and C++ APIs live |
| [Lua API](docs/api/lua.md) | Script functions, one by one |
| [Game and input API](docs/scripting/api.md) | `game`, `object` and `input` tables |
| [C++ classes](docs/api/cpp-classes.md) | Engine classes |
| [C++ functions and enums](docs/api/cpp-functions.md) | Free functions and enum types |
| [Adding Lua bindings](docs/scripting/extending-lua-api.md) | Expose new C++ functions to scripts |

### Guides

| Topic | Pages |
|---|---|
| Getting started | [Overview](docs/getting-started/index.md) · [Installation](docs/getting-started/installation.md) · [Build and run](docs/getting-started/building.md) · [First scene](docs/getting-started/first-scene.md) |
| Editor | [Overview](docs/editor/index.md) · [Scene and viewport](docs/editor/scene-workflow.md) · [Explorer and Properties](docs/editor/panels.md) · [Project browser](docs/editor/project-browser.md) · [Preferences](docs/editor/preferences.md) · [Shortcuts](docs/editor/shortcuts.md) |
| Lua scripting | [Overview](docs/scripting/index.md) · [Lua essentials](docs/scripting/lua-basics.md) · [Lifecycle](docs/scripting/lifecycle.md) · [Examples](docs/scripting/examples.md) · [Debugging](docs/scripting/debugging.md) |
| Engine | [Architecture](docs/engine/index.md) · [Objects and transforms](docs/engine/objects-and-transforms.md) · [Components](docs/engine/components.md) · [Rendering](docs/engine/rendering.md) · [Serialization](docs/engine/serialization.md) · [Status and limitations](docs/engine/status-and-limitations.md) |
| Development | [Developer guide](docs/development/index.md) · [Project structure](docs/development/project-structure.md) · [Adding components](docs/development/adding-components.md) · [Editor functionality](docs/development/editor-integration.md) · [Customization](docs/development/customization.md) · [Testing](docs/development/testing.md) · [Source map](docs/development/source-maintenance.md) |
| Help | [Troubleshooting](docs/troubleshooting/index.md) · [FAQ](docs/troubleshooting/faq.md) |

The docs are also a [VitePress](https://vitepress.dev/) site. To browse it locally (needs Node.js):

```powershell
npm install
npm run docs:dev
```

## 🗺️ Status

**Current milestone: 4, core scene components and Lua gameplay scripts.**

| Working | Not yet |
|---|---|
| Scene editing and transforms | Physics simulation and collision callbacks |
| Component data and Properties panel | Lights and shadows on materials |
| JSON save and load | Rendering through scene cameras |
| Lua scripts with Play / Pause / Stop | Audio |
| Editor camera and preferences | Undo / redo (menu items are disabled) |
| Collider and light guides | Asset importing and game packaging |

## 🤝 Contributing

Build, run the tests and update the docs before opening a pull request.
See [Contributing](docs/contributing.md).
