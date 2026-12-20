# Extending the Engine

The engine is source-customizable. It does not use a plugin registry or dynamic
component registry, so a complete feature normally requires coordinated changes
to scene data, UI, serialization, rendering, Lua, tests, and documentation.

## Extension checklist

Before adding a feature, decide which surfaces it must affect:

| Surface | Typical files |
|---|---|
| Scene data | `Engine/Scene/Scene.h`, `Scene.cpp` |
| Inspector UI | `Engine/Core/Application.cpp` |
| Scene view | `Application.cpp` drawing and picking helpers |
| JSON save/load | `Engine/Serialization/SceneSerializer.cpp` |
| Lua runtime | `Engine/Scripting/ScriptRuntime.h/.cpp` |
| Lua completion | `Engine/EditorUI/LuaCodeEditor.cpp` |
| Editor preferences | `EditorPreferences.h/.cpp`, `EditorTheme.h/.cpp` |
| Tests | `Tests/*.cpp`, `CMakeLists.txt` |
| Documentation | `docs/**/*.md` |

```mermaid
flowchart LR
    A[Scene data] --> B[Inspector]
    A --> C[Serializer]
    A --> D[Rendering]
    A --> E[Lua bindings]
    B --> F[sceneDirty]
    C --> G[Scene JSON]
    E --> H[Lua scripts]
```

## Add an object property

Object properties may be stored directly in `GameObject` or in a component.

### 1. Add the C++ field

Example scalar property in `Engine/Scene/Scene.h`:

```cpp
struct GameObject {
    // Existing fields...
    float speed = 1.0f;
};
```

Use an existing type such as `bool`, `float`, `Vector3`, `Color`, `std::string`,
or an engine enum.

### 2. Add Inspector controls

Inside the selected-object section of `Application::Run`:

```cpp
if (ImGui::DragFloat(
        "Speed",
        &selectedObject->speed,
        0.1f,
        0.0f,
        1000.0f,
        "%.2f")) {
    selectedObject->speed =
        std::clamp(selectedObject->speed, 0.0f, 1000.0f);
    sceneDirty = true;
}
```

Set `sceneDirty = true` after every accepted edit.

### 3. Add serialization

Save:

```cpp
document["objects"].push_back({
    // Existing object fields...
    {"speed", object.speed}
});
```

Load:

```cpp
if (!transform.contains("speed") ||
    !transform["speed"].is_number()) {
    return false;
}
object.speed = transform["speed"].get<float>();
if (!std::isfinite(object.speed) ||
    object.speed < 0.0f) {
    return false;
}
```

Prefer a nested component object only when the property belongs to a feature
component rather than the core object.

### 4. Update copy paths

Every duplicate or copy operation must copy the field. Search for
`copy.transform` and `copy.has...` assignments in `Application.cpp`.

### 5. Optionally expose to Lua

Add a C function to `ScriptRuntime.cpp`, declare it in `ScriptRuntime.h`, and
register it in `RegisterApi`.

```cpp
int ScriptRuntime::GetSpeed(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "script object no longer exists");
    }
    lua_pushnumber(state, object->speed);
    return 1;
}
```

Then add the Lua API entry to `LuaCodeEditor::ApiEntries`.

## Add a new object type

1. Add an enum value to `ObjectType`.
2. Update `ObjectTypeName`.
3. Update `ParseObjectType`.
4. Update primitive rendering in `DrawSceneObject`.
5. Update viewport picking if object geometry differs.
6. Update the Create menu and context menus.
7. Update object JSON save/load.
8. Add scene tests.

Example enum change:

```cpp
enum class ObjectType {
    Empty,
    Cube,
    Sphere,
    Plane,
    Cylinder
};
```

Do not assume serialization or rendering updates automatically.

## Add a component

1. Declare a component struct in `Engine/Scene/Scene.h`.
2. Add `hasX` and `XComponent x` fields to `GameObject`.
3. Add creation logic to the Inspector popup.
4. Add a collapsible Inspector section.
5. Add remove-component context logic.
6. Add save/load JSON.
7. Add duplicate-copy and scene-load handling.
8. Add runtime behavior if the component is interactive.
9. Add Lua bindings only if scripts need access.
10. Add tests.

```cpp
struct HealthComponent {
    bool enabled = true;
    float health = 100.0f;
};

bool hasHealth = false;
HealthComponent health;
```

A component remains inactive unless C++ runtime code reads it. Serialization
alone does not implement behavior.

## Add an engine system

There is currently no service registry or system base class.

Create a plain class:

```cpp
class HealthSystem {
public:
    void Update(Scene& scene, float deltaTime);
};
```

Own it in `Application`:

```cpp
HealthSystem m_healthSystem;
```

Call it from `Application::Run`:

```cpp
if (isPlaying && !isPaused) {
    m_healthSystem.Update(m_scene, std::min(GetFrameTime(), 0.1f));
}
```

This example is pseudocode for architecture; it is not an existing system.

## Add an Inspector panel

The Inspector is currently built inside `Application::Run`.

```cpp
if (selectedObject->hasHealth) {
    const bool open = ImGui::CollapsingHeader(
        "Health",
        ImGuiTreeNodeFlags_DefaultOpen);
    if (open) {
        if (ImGui::DragFloat(
                "Health",
                &selectedObject->health.health,
                1.0f,
                0.0f,
                1000.0f)) {
            sceneDirty = true;
        }
    }
}
```

Use right-click context items to remove or duplicate component data.

## Add an editor panel

For a normal in-engine panel:

```cpp
if (showMyPanel) {
    ImGui::Begin("My Panel", &showMyPanel);
    ImGui::Text("Panel content");
    ImGui::End();
}
```

To persist visibility, add the boolean to `EditorLayoutSettings`, update JSON
save/load, validate layout fields, and include it in `PreferencesEqual`.

## Add a toolbar button

Toolbar controls are direct ImGui controls in `Application::Run`.

```cpp
ImGui::SameLine();
if (ImGui::Button("My Tool")) {
    status = "My tool activated";
}
```

No button registry exists.

## Add a custom menu

Use a menu block inside `BeginMenuBar`:

```cpp
if (ImGui::BeginMenu("Tools")) {
    if (ImGui::MenuItem("Run My Tool")) {
        status = "Tool ran";
    }
    ImGui::EndMenu();
}
```

## Add Lua functions

1. Add `static int MyFunction(lua_State*)` to `ScriptRuntime.h`.
2. Implement argument checks in `ScriptRuntime.cpp`.
3. Register in `RegisterApi`.
4. Return the exact Lua return count.
5. Use `luaL_error` for invalid arguments.
6. Add a Lua API entry to `LuaCodeEditor::ApiEntries`.
7. Add a runtime test.

Global registration:

```cpp
PushRuntimeFunction(state, this, MyFunction);
lua_setglobal(state, "my_function");
```

Table registration:

```cpp
lua_newtable(state);
PushRuntimeFunction(state, this, MyFunction);
lua_setfield(state, -2, "my_function");
lua_setglobal(state, "engine");
```

See [Adding Lua bindings](/scripting/extending-lua-api).

## Font customization

Place fonts in:

```text
Fonts/ge_font/
Fonts/ed_font/
```

- `ge_font` is used for engine UI text.
- `ed_font` is used for Lua editor text.
- `.ttf` and `.otf` files are supported.
- Regular/Medium/Normal filenames are preferred.

## Editor preferences

Add preferences fields to `EditorPreferences.h` and update:

- `LoadPreferences`
- `SavePreferences`
- `ValidLayout` or theme validation
- `PreferencesEqual`

Preferences are saved to:

```text
%APPDATA%\Custom3DGameEngine\editor-settings.json
```

## Serialization rules

Serialization should reject:

- Wrong JSON types
- Missing required fields
- NaN or infinite numbers
- Negative values where the engine requires positive values
- Invalid enum strings
- Duplicate object IDs

Failed loads must preserve the existing `Scene`.

## Testing additions

The repository defines three CTest targets:

- `SceneSerializerTests`
- `EditorPreferencesTests`
- `LuaScriptWorkspaceTests`

Add a test for every non-trivial field and runtime behavior. Test:

- Valid values
- Invalid values
- Default values
- Save/load round trips
- Duplicate object copies
- Lua positive behavior
- Lua invalid arguments

## Build after source changes

```powershell
$env:PATH='C:\msys64\mingw64\bin;'+$env:PATH
cmake --build build --config Release --parallel 4
& 'C:\msys64\mingw64\bin\ctest.exe' --test-dir build --output-on-failure
```
