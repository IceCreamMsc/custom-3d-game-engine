#!/usr/bin/env bash
cd /c/Users/p4884/OneDrive/Documents/GitHub/custom-3d-game-engine
mkdir -p /tmp/cmake_fresh
/c/msys64/mingw64/bin/cmake -B /tmp/cmake_fresh -G "MinGW Makefiles" -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++