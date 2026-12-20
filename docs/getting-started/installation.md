# Installation

The engine is developed and tested on Windows with MSYS2 MinGW64. CMake fetches
Raylib, Dear ImGui, rlImGui, ImGuiColorTextEdit, nlohmann/json, and Lua.

## Install MSYS2

1. Install MSYS2.
2. Open the MSYS2 MinGW64 shell.
3. Install the build toolchain:

```sh
pacman -S --needed mingw-w64-x86_64-toolchain mingw-w64-x86_64-cmake mingw-w64-x86_64-ninja
```

The repository configuration also expects these executables under:

```text
C:\msys64\mingw64\bin
C:\msys64\usr\bin
```

## Clone the repository

```powershell
git clone https://github.com/IceCreamMsc/custom-3d-game-engine.git
Set-Location custom-3d-game-engine
```

Internet access is required on a first configure or if CMake dependencies are not cached.

## Required project structure

Run the executable from the repository root. It loads:

- `Assets/Fonts/JetBrainsMono-Regular.ttf`
- `Assets/Scenes/Untitled.scene.json`
- `Scripts/` for Lua assets

## Next step

Continue with [Requirements](requirements.md), then [Building](building.md).
