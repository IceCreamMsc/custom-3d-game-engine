# Build and run

## Configure

```powershell
$env:PATH='C:\msys64\mingw64\bin;C:\msys64\usr\bin;'+$env:PATH

cmake -S . -B build -G Ninja `
  "-DCMAKE_MAKE_PROGRAM=C:/msys64/mingw64/bin/ninja.exe" `
  "-DCMAKE_CXX_COMPILER=C:/msys64/mingw64/bin/g++.exe" `
  "-DCMAKE_BUILD_TYPE=Release"
```

## Build

```powershell
cmake --build build --config Release --parallel 4
```

The executables are written to:

```text
Builds\GameEngineLauncher.exe
Builds\GameEngine.exe
```

## Run

```powershell
.\Builds\GameEngineLauncher.exe
```

The launcher finds the project folder on its own, so it can also be double-clicked in Explorer. It
creates scenes under `Assets/Scenes/`, lists recent ones and opens the editor. To skip it, run
`.\Builds\GameEngine.exe` from the repository root, optionally followed by a scene file path.

The MinGW targets are linked with `-static`.

## Run tests

```powershell
$env:PATH='C:\msys64\mingw64\bin;'+$env:PATH
& 'C:\msys64\mingw64\bin\ctest.exe' --test-dir build --output-on-failure
```
