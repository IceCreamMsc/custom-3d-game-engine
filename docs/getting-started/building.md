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

The executable is written to:

```text
Builds\GameEngine.exe
```

## Run

```powershell
$env:PATH='C:\msys64\mingw64\bin;'+$env:PATH
.\Builds\GameEngine.exe
```

The MinGW target is linked with `-static`.

## Run tests

```powershell
$env:PATH='C:\msys64\mingw64\bin;'+$env:PATH
& 'C:\msys64\mingw64\bin\ctest.exe' --test-dir build --output-on-failure
```
