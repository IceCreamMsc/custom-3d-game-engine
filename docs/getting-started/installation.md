# Installation

The repository's documented and tested build environment is Windows with MSYS2
MinGW64.

## Install tools

Install MSYS2, then open the MinGW64 shell and install:

```sh
pacman -S --needed mingw-w64-x86_64-toolchain \
  mingw-w64-x86_64-cmake mingw-w64-x86_64-ninja
```

The repository assumes the following executables are available:

```text
C:\msys64\mingw64\bin
C:\msys64\usr\bin
```

## Clone

```powershell
git clone https://github.com/IceCreamMsc/custom-3d-game-engine.git
Set-Location custom-3d-game-engine
```

## Verify assets

Start the process from the repository root. The application looks for:

```text
Assets/Fonts/JetBrainsMono-Regular.ttf
Assets/Scenes/Untitled.scene.json
Scripts/
```

If a font is missing, the UI falls back to a Windows Consolas font or an ImGui
default where available.
