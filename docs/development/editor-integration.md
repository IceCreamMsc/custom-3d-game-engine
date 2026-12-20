# Editor Integration

The editor is implemented in `Application::Run`. There is no panel/plugin API.

## Add a panel

```cpp
if (showMyPanel) {
    ImGui::Begin("My Panel", &showMyPanel);
    ImGui::Text("Custom editor panel");
    ImGui::End();
}
```

## Add a menu

Place the menu in `BeginMenuBar` and call the existing popup or state action.

## Persist state

Add fields to `EditorLayoutSettings` or `ThemeSettings`, update JSON load/save,
and include it in `PreferencesEqual`.
