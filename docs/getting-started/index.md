# Getting started

This guide starts with the repository you have, not an assumed exported project
format. The engine uses the repository working directory as the project root.

## System at a glance

The executable opens a Raylib window and draws a Dear ImGui editor interface.
The main systems are:

- `Scene` for object and component data.
- `SceneSerializer` for JSON scene documents.
- `Application` for the frame loop and editor UI.
- `ScriptRuntime` for Lua states and lifecycle callbacks.
- `LuaScriptWorkspace` for open script documents.

## Recommended workflow

1. Build and launch the engine.
2. Create or open a scene.
3. Add a primitive and select it.
4. Configure components in the Inspector.
5. Attach or open a Lua script.
6. Press Play to execute enabled scripts.
7. Press Stop to restore the editor scene snapshot.

## Documentation map

- [Installation](/getting-started/installation)
- [Build and run](/getting-started/building)
- [Your first scene](/getting-started/first-scene)
- [Editor guide](/editor/)
- [Lua scripting](/scripting/)
- [C++ development](/development/)
