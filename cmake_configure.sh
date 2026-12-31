#!/usr/bin/env bash
cd /c/Users/p4884/OneDrive/Documents/GitHub/custom-3d-game-engine
rm -rf build_release
/c/msys64/mingw64/bin/cmake -B build_release -G Ninja \
    -DCMAKE_C_COMPILER=/c/msys64/mingw64/bin/gcc \
    -DCMAKE_CXX_COMPILER=/c/msys64/mingw64/bin/g++ \
    -DCMAKE_MAKE_PROGRAM=/c/msys64/mingw64/bin/ninja.exe \
    -DCMAKE_BUILD_TYPE=Release