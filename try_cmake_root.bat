@echo off
set "CMAKE=C:\msys64\mingw64\bin\cmake.exe"
set "BUILD_DIR=C:\custom_build"
rmdir /s /q "%BUILD_DIR%" 2>nul
"%CMAKE%" -B "%BUILD_DIR%" -G Ninja -DCMAKE_C_COMPILER=/c/msys64/mingw64/bin/gcc -DCMAKE_CXX_COMPILER=/c/msys64/mingw64/bin/g++ -DCMAKE_MAKE_PROGRAM=/c/msys64/mingw64/bin/ninja.exe