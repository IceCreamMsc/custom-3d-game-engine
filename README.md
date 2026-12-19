# Custom 3D Game Engine

A C++20 desktop game engine editor built with Raylib and Dear ImGui.

## Current milestone

Milestone 1 — Foundation:
- CMake-based workspace
- Raylib rendering backend
- Dear ImGui and rlImGui editor UI
- Resizable editor shell
- 3D viewport with orbit camera, grid, axes, and cube
- Shaded/wireframe modes
- Outliner, inspector, toolbar, and content-browser placeholder panels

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
