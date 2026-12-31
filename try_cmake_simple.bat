@echo off
set "PATH=C:\msys64\mingw64\bin;C:\msys64\usr\bin;%PATH%"
set "BUILD_DIR=C:\Users\p4884\AppData\Local\Temp\dsh-VAmogk\cmake_simple"
mkdir "%BUILD_DIR%"
cmake -B "%BUILD_DIR%" -G "Ninja"