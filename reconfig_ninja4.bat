@echo off
set "PATH=C:\msys64\mingw64\bin;%PATH%"
cd "C:\Users\p4884\OneDrive\Documents\GitHub\custom-3d-game-engine"
C:\msys64\mingw64\bin\cmake -B build_ninja -G "Ninja" -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++ -DCMAKE_MAKE_PROGRAM=C:\msys64\mingw64\bin\ninja.exe