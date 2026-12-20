# Build Errors

## CMake or Ninja not found

Add MSYS2 MinGW64 and usr/bin to `PATH`:

```powershell
$env:PATH='C:\msys64\mingw64\bin;C:\msys64\usr\bin;'+$env:PATH
```

## Compiler or DLL errors

Ensure commands are launched with the MinGW `bin` directory on `PATH`, and use
the matching compiler configured in CMake.

## Clean rebuild

```powershell
& 'C:\msys64\mingw64\bin\ninja.exe' -C build -t clean
& 'C:\msys64\mingw64\bin\cmake.exe' --build build --parallel 4
```

## Test DLL errors

CTest may need the MinGW runtime directory on `PATH` even if the executable itself
uses static linking.
