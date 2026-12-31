@echo off
cd "C:\Users\p4884\OneDrive\Documents\GitHub\custom-3d-game-engine"

:: Set up MinGW paths
set "PATH=C:\msys64\mingw64\bin;%PATH%"
set "CC=gcc"
set "CXX=g++"

:: Remove old build directory if exists
if exist build_release rmdir /s /q build_release 2>nul

:: Configure CMake
cmake -B build_release -G "Ninja" -DCMAKE_BUILD_TYPE=Release

:: Build
cmake --build build_release --config Release

echo.
echo Build complete!
echo.
echo Launcher executable: build_release\GameEngineLauncher.exe
echo Main engine: build_release\GameEngine.exe