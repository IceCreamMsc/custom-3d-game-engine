@echo off
set "CMAKE=C:\msys64\mingw64\bin\cmake.exe"
set "BUILD_DIR=C:\Users\p4884\AppData\Local\Temp\dsh-VAmogk\try_gen"
mkdir "%BUILD_DIR%"
"%CMAKE%" -B "%BUILD_DIR%" -G "MinGW Makefiles" -DCMAKE_C_COMPILER=/c/msys64/mingw64/bin/gcc -DCMAKE_CXX_COMPILER=/c/msys64/mingw64/bin/g++ -DCMAKE_MAKE_PROGRAM=/c/msys64/mingw64/bin/mingw32-make.exe
echo.
echo CMake configure completed!
echo.
echo Build directory contents:
dir "%BUILD_DIR%"