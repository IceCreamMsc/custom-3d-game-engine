# C++ Function Reference

## Scene helpers

```cpp
const char* Engine::ObjectTypeName(ObjectType type);
bool Engine::ParseObjectType(const std::string& name, ObjectType& type);
```

`ObjectTypeName` returns `Empty` for an unknown enum switch outcome.
`ParseObjectType` is exact-case and accepts `Empty`, `Cube`, `Sphere`, and `Plane`.

## Preferences

```cpp
bool Engine::EditorUI::LoadPreferences(EditorPreferences&, std::string& error);
bool Engine::EditorUI::SavePreferences(const EditorPreferences&, std::string& error);
bool Engine::EditorUI::PreferencesEqual(const EditorPreferences&,
                                        const EditorPreferences&);
```

## Theme

```cpp
void Engine::EditorUI::ApplyTheme(const ThemeSettings&);
bool Engine::EditorUI::DrawSplitter(const char* id,
                                    bool vertical,
                                    float* size,
                                    float minimum,
                                    float maximum,
                                    float thickness = 5.0f);
```
