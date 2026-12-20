# Troubleshooting

## Build

Add MSYS2 tools to `PATH`:

```powershell
$env:PATH='C:\msys64\mingw64\bin;C:\msys64\usr\bin;'+$env:PATH
```

If a test executable cannot find DLLs, add the MinGW `bin` directory to `PATH`
before running CTest.

## Runtime

Start the executable from the repository root so project-relative assets resolve.

## Scene loading

Open failures include invalid JSON, unsupported version, invalid object fields,
duplicate IDs, or invalid component ranges.

## Lua

Common errors:

- Non-finite or missing transform arguments
- Missing or non-string input key
- Infinite loop exceeding the instruction budget
- Missing external script file
- `start` or `update` defined as a non-function
