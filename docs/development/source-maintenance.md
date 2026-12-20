# Source maintenance map

This page describes how to navigate and modify the C++ source safely.

## Main source areas

| Area | File(s) | Responsibility |
|---|---|---|
| Executable entry | `Source/main.cpp` | Construct and run `Application` |
| Application/editor | `Engine/Core/Application.h/.cpp` | Window, frame loop, viewport, UI, Play mode |
| Scene model | `Engine/Scene/Scene.h/.cpp` | `GameObject`, components, object lookup |
| Serialization | `Engine/Serialization/SceneSerializer.h/.cpp` | JSON scene save/load |
| Lua runtime | `Engine/Scripting/ScriptRuntime.h/.cpp` | Lua states, bindings, lifecycle |
| Lua workspace | `Engine/EditorUI/LuaScriptWorkspace.h/.cpp` | Open Lua documents and file operations |
| Lua editor | `Engine/EditorUI/LuaCodeEditor.h/.cpp` | Text editor, completions, API metadata |
| Preferences | `Engine/EditorUI/EditorPreferences.h/.cpp` | Layout and theme JSON |
| Theme | `Engine/EditorUI/EditorTheme.h/.cpp` | Dear ImGui colors and splitters |

## Ownership rules

- `Application` owns `m_scene`, the code font pointer, and the top-level frame.
- `Scene` owns the `GameObject` vector.
- `LuaScriptWorkspace` owns open `LuaScriptDocument` instances.
- `LuaScriptDocument` owns a `LuaCodeEditor`.
- `ScriptRuntime` owns Lua states and closes them in `Stop()`.
- `GameObject*` results from `Scene::FindObject()` are non-owning.
- Lua callbacks must not store `GameObject*` beyond the callback frame.

## Where to change a feature

| Feature | Files to inspect |
|---|---|
| Object property | `Scene.h`, `Application.cpp`, `SceneSerializer.cpp`, tests |
| Component | `Scene.h`, `Application.cpp`, `SceneSerializer.cpp`, Lua runtime |
| Viewport rendering | `Application.cpp` drawing helpers |
| Gizmo behavior | `Application.cpp` gizmo helpers and frame loop |
| Lua function | `ScriptRuntime.h/.cpp`, `LuaCodeEditor.cpp`, tests |
| Scene save/load | `SceneSerializer.h/.cpp`, `Tests/SceneSerializerTests.cpp` |
| Editor layout | `EditorPreferences.h/.cpp`, `Application.cpp` |
| Editor theme | `EditorTheme.h/.cpp`, `Application.cpp` |
| Script tab behavior | `Application.cpp`, `LuaScriptWorkspace.h/.cpp` |

## Application structure

`Application::Run()` is the integration hub for editor behavior. It intentionally
keeps frame-local state together so UI actions can update `Scene` directly.

The major regions in the method are:

1. Play-mode runtime update.
2. Menu bar.
3. Outliner.
4. Scene and Lua center workspace.
5. Inspector.
6. Bottom panel.
7. Status bar.

When extending editor UI, avoid duplicating scene mutation logic. Use existing
`sceneDirty = true` assignments and Scene lookup methods.

## Lua registration map

Use [Lua binding guide](/scripting/extending-lua-api) for complete examples.

In `ScriptRuntime.cpp`:

- `RegisterApi()` creates global/table bindings.
- `PushRuntimeFunction()` creates C closures with a `ScriptRuntime*` upvalue.
- `FromLua()` recovers that runtime pointer.
- `CurrentObject()` resolves the attached object by `m_currentObjectId`.
- `CallLifecycle()` sets the current object and invokes `start` or `update`.

Add a new binding beside the table it belongs to. If it needs object state,
use `CurrentObject()`; if it needs input or logging, use `FromLua()`.

## Serialization maintenance

`SceneSerializer.cpp` has separate JSON conversion and validation helpers.

For a new component:

1. Add save JSON in `SceneSerializer::Save`.
2. Add validation in `ReadComponents`.
3. Set `has...` only after all required fields validate.
4. Update legacy compatibility only if the component is truly optional.
5. Add round-trip and invalid-JSON tests.

## Safe modification workflow

1. Identify every surface that reads or writes the feature.
2. Change the data model.
3. Add Inspector UI.
4. Add serialization.
5. Add rendering or runtime behavior.
6. Add Lua bindings and completion metadata.
7. Add tests.
8. Build and run CTest.

## Comments and naming

Keep comments for ownership, lifetime, failure behavior, and cross-system
dependencies. Do not add comments that only repeat C++ syntax.

Use descriptive names for large or frame-loop functions. Preserve public API names
unless the repository explicitly adopts a naming migration.
