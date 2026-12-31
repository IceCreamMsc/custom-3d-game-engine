@echo off
set "PATH=C:\msys64\mingw64\bin;%PATH%"
cd /d C:\Users\p4884\OneDrive\Documents\GitHub\custom-3d-game-engine
/c/msys64/mingw64/bin/cmake -B build_mingw -G "MinGW Makefiles" -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++ -DCMAKE_MAKE_PROGRAM=/c/msys64/mingw64/bin/mingw32-make.exe