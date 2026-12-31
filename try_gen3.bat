@echo off
set "CMAKE=C:\msys64\mingw64\bin\cmake.exe"
set "PATH_CUSTOM=C:\msys64\mingw64\bin;C:\msys64\usr\bin;%PATH%
set "BUILD_DIR=C:\Users\p4884\AppData\Local\Temp\dsh-VAmogk\try_gen3"
mkdir "%BUILD_DIR%"
set PATH=%PATH_CUSTOM%
"%CMAKE%" -B "%BUILD_DIR%" -G "MinGW Makefiles" -DCMAKE_C_COMPILER=/c/msys64/mingw64/bin/gcc -DCMAKE_CXX_COMPILER=/c/msys64/mingw64/bin/g++ -DCMAKE_MAKE_PROGRAM=/c/msys64/mingw64/bin/mingw32-make.exe