# Inspector Customization

The Inspector is currently built directly in `Application::Run`.

To add a property:

1. Add a field to the relevant component structure.
2. Add UI code in the Inspector's component section.
3. Call the existing `sceneDirty` flag when values change.
4. Add JSON serialization and validation.

Example for a scalar field:

```cpp
if (ImGui::DragFloat("Speed", &selectedObject->rigidBody.mass,
                     0.05f, 0.01f, 100000.0f, "%.2f")) {
    sceneDirty = true;
}
```

Use an existing component as a template and keep invalid values clamped.
