# Resources

## Resource types

The repository has explicit resource handling only for:

- Scene JSON files.
- Lua source files.
- Font files.
- Imported regular files copied by the project browser.
- ImGui and Lua editor objects owned in memory.

## Ownership

- `Scene` owns `std::vector<GameObject>`.
- `LuaScriptWorkspace` owns `std::unique_ptr<LuaScriptDocument>`.
- Each `LuaScriptDocument` owns a `LuaCodeEditor`.
- `ScriptRuntime` owns Lua states and closes them in `Stop()` or its destructor.
- Raylib render texture and editor font ownership is managed by application lifecycle code.

## No asset database

There is no asset registry, UUID map, reference count system, importer database,
or async resource loader.
