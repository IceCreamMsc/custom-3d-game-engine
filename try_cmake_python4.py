#!/usr/bin/env python3
"""
CMake configuration helper for the 3D game engine project.

Sets up the MinGW toolchain and configures CMake with the Ninja generator.
"""
import subprocess
import os
import shutil
import sys

# --- Configuration ---
CMAKE_EXE = r"C:\msys64\mingw64\bin\cmake.exe"
NINJA_EXE = r"C:\msys64\mingw64\bin\ninja.exe"
GCC_EXE = r"C:\msys64\mingw64\bin\gcc.exe"
GXX_EXE = r"C:\msys64\mingw64\bin\g++.exe"
BUILD_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), "build")
PROJECT_DIR = os.path.dirname(os.path.abspath(__file__))

# --- Validate toolchain ---
for tool, path in [("cmake", CMAKE_EXE), ("ninja", NINJA_EXE),
                    ("gcc", GCC_EXE), ("g++", GXX_EXE)]:
    if not os.path.isfile(path):
        print(f"ERROR: {tool} not found at {path}")
        sys.exit(1)

# --- Clean and recreate build directory ---
if os.path.exists(BUILD_DIR):
    shutil.rmtree(BUILD_DIR)
os.makedirs(BUILD_DIR, exist_ok=True)

# --- Set environment variables (avoids /c/ path issues) ---
env = os.environ.copy()
env["CC"] = "gcc"
env["CXX"] = "g++"
env["PATH"] = r"C:\msys64\mingw64\bin" + os.pathsep + env.get("PATH", "")

# --- Run CMake configure ---
args = [
    CMAKE_EXE,
    "-B", BUILD_DIR,
    "-G", "Ninja",
    "-DCMAKE_BUILD_TYPE=Release",
    f"-DCMAKE_MAKE_PROGRAM={NINJA_EXE}",
]

print(f"Running: {CMAKE_EXE} {' '.join(args)}")
print(f"Build dir: {BUILD_DIR}")
print(f"Project dir: {PROJECT_DIR}")

result = subprocess.run(args, capture_output=True, text=True, cwd=PROJECT_DIR, env=env)

print("\n=== STDOUT ===")
print(result.stdout)
print("=== STDERR ===")
print(result.stderr)
print(f"\nReturn code: {result.returncode}")

if result.returncode == 0:
    print("\n✅ CMake configure succeeded!")
    print(f"Run: ninja -C {BUILD_DIR}")
else:
    print("\n❌ CMake configure failed.")
    sys.exit(1)