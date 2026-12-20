# Adding editor functionality

The editor UI is not plugin-based. Add menus and panels inside
`Application::Run`.

## Add a menu item

```cpp
if (ImGui::BeginMenu("My Menu")) {
    if (ImGui::MenuItem("My Action")) {
        status = "My action ran";
    }
    ImGui::EndMenu();
}
```

## Add a panel

```cpp
if (showMyPanel) {
    ImGui::Begin("My Panel", &showMyPanel);
    ImGui::Text("Panel content");
    ImGui::End();
}
```

## Persist panel state

Add a boolean to `EditorLayoutSettings`, update JSON load/save, validate it, and
include it in `PreferencesEqual`.

## Add toolbar actions

Toolbar actions are direct ImGui controls in `Application::Run`. No generic
toolbar registration API exists.
