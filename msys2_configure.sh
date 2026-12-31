#!/usr/bin/env bash
cd /c/Users/p4884/OneDrive/Documents/GitHub/custom-3d-game-engine
export PATH="/c/msys64/mingw64/bin:/c/msys64/usr/bin:$PATH"
export CC=gcc
export CXX=g++
export CMAKE_MAKE_PROGRAM=/c/msys64/mingw64/bin/mingw32-make.exe

# Remove old build dir
rm -rf /tmp/build_new

# Configure with MinGW Makefiles
/c/msys64/mingw64/bin/cmake -B /tmp/build_new -G "MinGW Makefiles" \
  -DCMAKE_C_COMPILER=gcc \
  -DCMAKE_CXX_COMPILER=g++ \
  2>&1

echo "---CONFIGURE COMPLETE---"