# Testing

CTest defines three standalone tests:

- `SceneSerializerTests`
- `EditorPreferencesTests`
- `LuaScriptWorkspaceTests`

## Run

```powershell
$env:PATH='C:\msys64\mingw64\bin;'+$env:PATH
& 'C:\msys64\mingw64\bin\ctest.exe' --test-dir build --output-on-failure
```

## Test coverage

The scene tests cover round-trip data, legacy loading, Lua runtime behavior,
external script loading, syntax validation, and instruction limits.

The preference test covers preferences round-trip and invalid JSON.

The workspace test covers file creation, dirty state, save/reload/save-as,
completion candidates, and duplicate tab prevention.
