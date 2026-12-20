# C++ function and enum reference

## Scene helpers

```cpp
const char* Engine::ObjectTypeName(ObjectType type);
bool Engine::ParseObjectType(
    const std::string& name,
    ObjectType& type);
```

`ParseObjectType` is exact-case and accepts `Empty`, `Cube`, `Sphere`, and `Plane`.

## Preferences

```cpp
bool Engine::EditorUI::LoadPreferences(
    EditorPreferences&,
    std::string& error);

bool Engine::EditorUI::SavePreferences(
    const EditorPreferences&,
    std::string& error);

bool Engine::EditorUI::PreferencesEqual(
    const EditorPreferences& lhs,
    const EditorPreferences& rhs);
```

## Theme

```cpp
void Engine::EditorUI::ApplyTheme(
    const ThemeSettings&);

bool Engine::EditorUI::DrawSplitter(
    const char* id,
    bool vertical,
    float* size,
    float minimum,
    float maximum,
    float thickness = 5.0f);
```

## Enums

```cpp
enum class ObjectType {
    Empty,
    Cube,
    Sphere,
    Plane
};

enum class LightType {
    Directional,
    Point,
    Spot
};

enum class ColliderShape {
    Box,
    Sphere,
    Capsule
};

enum class ThemeMode {
    Dark,
    Light
};
```
