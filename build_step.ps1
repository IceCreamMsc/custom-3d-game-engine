$env:PATH = "C:\msys64\mingw64\bin;" + $env:PATH
$env:CC = "gcc"
$env:CXX = "g++"
cmake -B "C:\Users\p4884\OneDrive\Documents\GitHub\custom-3d-game-engine\build_release" -G "Ninja" -DCMAKE_BUILD_TYPE=Release -DCMAKE_MAKE_PROGRAM="C:\msys64\mingw64\bin\ninja.exe"