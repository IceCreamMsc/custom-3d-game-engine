#!/usr/bin/env python3
import subprocess
import os
import shutil

# Use DSH temp directory which has fewer permission issues
build_dir = "C:\\Users\\p4884\\AppData\\Local\\Temp\\dsh-VAmogk\\cmake_test"
if os.path.exists(build_dir):
    shutil.rmtree(build_dir)

os.makedirs(build_dir, exist_ok=True)

# Run cmake configure
cmake_exe = "/c/msys64/mingw64/bin/cmake.exe"
args = [
    cmake_exe,
    "-B", build_dir,
    "-G", "Ninja",
    "-DCMAKE_C_COMPILER=/c/msys64/mingw64/bin/gcc",
    "-DCMAKE_CXX_COMPILER=/c/msys64/mingw64/bin/g++",
    "-DCMAKE_MAKE_PROGRAM=/c/msys64/mingw64/bin/ninja.exe"
]

print(f"Running: {cmake_exe} {' '.join(args)}")
result = subprocess.run(args, capture_output=True, text=True, cwd="C:/Users/p4884/OneDrive/Documents/GitHub/custom-3d-game-engine")

print("STDOUT:")
print(result.stdout)
print("STDERR:")
print(result.stderr)
print(f"Return code: {result.returncode}")