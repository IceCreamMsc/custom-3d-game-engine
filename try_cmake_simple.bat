@echo off
set "CMAKE=C:\msys64\mingw64\bin\cmake.exe"
set "BUILD_DIR=C:\Users\p4884\AppData\Local\Temp\dsh-VAmogk\build"
mkdir "%BUILD_DIR%"
"%CMAKE%" -B "%BUILD_DIR%" -G Ninja -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++ -DCMAKE_MAKE_PROGRAM=ninja