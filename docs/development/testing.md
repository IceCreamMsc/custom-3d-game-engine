# Test and build

## CMake targets

CTest defines:

- `SceneSerializerTests`
- `EditorPreferencesTests`
- `LuaScriptWorkspaceTests`

## Run tests

```powershell
$env:PATH='C:\msys64\mingw64\bin;'+$env:PATH
& 'C:\msys64\mingw64\bin\ctest.exe' --test-dir build --output-on-failure
```

## Scene test coverage

The scene tests cover JSON round trips, legacy scenes, Lua runtime, external
scripts, syntax validation, and instruction limits.

## Development checklist

- Build successfully.
- Run all CTest targets.
- Verify failed loads preserve existing scenes.
- Verify finite-value validation.
- Verify every Lua binding with positive and invalid arguments.
