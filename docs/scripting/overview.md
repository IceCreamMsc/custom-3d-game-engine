# Lua Scripting Overview

For a complete C++ binding tutorial, see
[Extending the Lua API](extending-lua-api.md).

The engine embeds Lua 5.4.8 using `lua_State` instances owned by `ScriptRuntime`.
Each enabled script receives its own Lua state and its own current-object ID.

## Where scripts belong

Use an object's right-click menu or Script Editor to attach a script.
The script component stores:

```cpp
bool enabled;
std::string sourcePath;
std::string source;
```

## Script types

- **Embedded:** source is stored in the scene JSON and `sourcePath` is empty.
- **File-backed:** source is loaded from `sourcePath` when Play starts.

File-backed scripts are reloaded from disk at runtime start.

## Available libraries

The runtime loads base, table, string, math, and UTF-8 libraries.
It removes `dofile`, `loadfile`, `require`, and `collectgarbage`.
It does not open package, I/O, OS, or debug libraries.

## Security and limits

- Scripts run with a 200,000-instruction budget per lifecycle execution.
- Infinite loops are stopped with an instruction-limit error.
- Filesystem and module loading APIs are not available.
- The script receives the engine object's transform only through `game`.
