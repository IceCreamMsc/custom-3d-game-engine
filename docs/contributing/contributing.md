# Contributing

## Before changing source

Build and run the test suite first.

```powershell
$env:PATH='C:\msys64\mingw64\bin;'+$env:PATH
& 'C:\msys64\mingw64\bin\cmake.exe' --build build --parallel 4
& 'C:\msys64\mingw64\bin\ctest.exe' --test-dir build --output-on-failure
```

## Good contribution areas

- New serializable components.
- Editor UI helpers.
- Lua bindings and tests.
- Documentation corrections.
- Runtime validation.
- Rendering improvements.

Keep source changes and documentation changes synchronized.
