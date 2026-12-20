# Lua scripting

The engine embeds Lua 5.4.8. Each enabled script gets a separate `lua_State`.
The Lua API exposes keyboard input and transform operations for the attached
object.

## Script component

```cpp
struct ScriptComponent {
    bool enabled = true;
    std::string sourcePath;
    std::string source;
};
```

An embedded script stores source in the scene. A file-backed script stores
`sourcePath` and reloads the file when Play starts.

## Available libraries

The runtime opens base, table, string, math, and UTF-8 libraries. It removes
`dofile`, `loadfile`, `require`, `collectgarbage`, I/O, OS, package, and debug
entry points.

## Next steps

- [Lua essentials](/scripting/lua-basics)
- [Lifecycle](/scripting/lifecycle)
- [Game and input API](/scripting/api)
- [Examples](/scripting/examples)
- [Debugging](/scripting/debugging)
- [Add C++ bindings](/scripting/extending-lua-api)
