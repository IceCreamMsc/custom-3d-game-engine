# Building

## Configure with MSYS2 MinGW64

Open PowerShell or VS Code from the repository root:

```powershell
$env:PATH='C:\msys64\mingw64\bin;C:\msys64\usr\bin;'+$env:PATH

cmake -S . -B build -G Ninja `
  "-DCMAKE_MAKE_PROGRAM=C:/msys64/mingw64/bin/ninja.exe" `
  "-DCMAKE_CXX_COMPILER=C:/msys64/mingw64/bin/g++.exe" `
  "-DCMAKE_BUILD_TYPE=Release"
```

The build creates or updates `Builds/GameEngine.exe`.
It also builds `Builds/LuaScriptEditor.exe`, the separate Lua code editor window.

## Build

```powershell
cmake --build build --config Release --parallel 4
```

## Run

```powershell
$env:PATH='C:\msys64\mingw64\bin;'+$env:PATH
.\Builds\GameEngine.exe
```

## Run tests

The CMake project defines three CTest targets:

```powershell
$env:PATH='C:\msys64\mingw64\bin;'+$env:PATH
& 'C:\msys64\mingw64\bin\ctest.exe' --test-dir build --output-on-failure
```

## VS Code tasks

The repository includes tasks for:

- Configure Engine
- Build Engine
- Run Engine

The Run Engine task depends on the Build Engine task.

## Clean rebuild

```powershell
& 'C:\msys64\mingw64\bin\ninja.exe' -C build -t clean
& 'C:\msys64\mingw64\bin\cmake.exe' --build build --parallel 4
```
