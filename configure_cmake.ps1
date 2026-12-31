param(
    [string]$BuildDir = "build_release",
    [string]$Generator = "Ninja"
)

# Set environment for MinGW
$env:PATH = "C:\msys64\mingw64\bin;" + $env:PATH
$env:CC = "/c/msys64/mingw64/bin/gcc.exe"
$env:CXX = "/c/msys64/mingw64/bin/g++.exe"
$env:CMAKE_MAKE_PROGRAM = "C:/msys64/mingw64/bin/ninja.exe"

Write-Host "Configuring CMake with build dir: $BuildDir, generator: $Generator"
Write-Host "PATH: $env:PATH"

& "C:\msys64\mingw64\bin\cmake.exe" -B "C:\Users\p4884\OneDrive\Documents\GitHub\custom-3d-game-engine\$BuildDir" -G "$Generator" `
    -DCMAKE_C_COMPILER:CMAKE_PATH="/c/msys64/mingw64/bin/gcc.exe" `
    -DCMAKE_CXX_COMPILER:CMAKE_PATH="/c/msys64/mingw64/bin/g++.exe" `
    -DCMAKE_MAKE_PROGRAM="C:/msys64/mingw64/bin/ninja.exe" `
    -DCMAKE_BUILD_TYPE=Release

Write-Host "Configuration complete"