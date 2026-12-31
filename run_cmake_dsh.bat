@echo off
set "PATH=C:\msys64\mingw64\bin;C:\msys64\usr\bin;%PATH%"
set "BUILD_DIR=C:\Users\p4884\AppData\Local\Temp\dsh-VAmogk\cmake_fresh"
mkdir "%BUILD_DIR%"
cmake -B "%BUILD_DIR%" -G "MinGW Makefiles" -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++ -DCMAKE_MAKE_PROGRAM=/c/msys64/mingw64/bin/mingw32-make.exe