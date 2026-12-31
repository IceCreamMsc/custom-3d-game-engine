@echo off
set "PATH=C:\msys64\mingw64\bin;%PATH%"
set "BUILD_DIR=C:\Users\p4884\AppData\Local\Temp\dsh-VAmogk\cmake_ninja_test"
mkdir "%BUILD_DIR%"
cmake -B "%BUILD_DIR%" -G "Ninja" -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++