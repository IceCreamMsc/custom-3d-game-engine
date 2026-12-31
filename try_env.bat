@echo off
set "CMAKE=C:\msys64\mingw64\bin\cmake.exe"
set "BUILD_DIR=C:\Users\p4884\AppData\Local\Temp\dsh-VAmogk\try_env"
mkdir "%BUILD_DIR%"
set CC=/c/msys64/mingw64/bin/gcc
set CXX=/c/msys64/mingw64/bin/g++
"%CMAKE%" -B "%BUILD_DIR%" -G "MinGW Makefiles" -DCMAKE_C_COMPILER=%CC% -DCMAKE_CXX_COMPILER=%CXX% -DCMAKE_MAKE_PROGRAM=/c/msys64/mingw64/bin/mingw32-make.exe