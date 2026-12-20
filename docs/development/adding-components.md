# Adding components

Components require source changes. There is no runtime registry.

## 1. Declare data

In `Engine/Scene/Scene.h`:

```cpp
struct HealthComponent {
    bool enabled = true;
    float health = 100.0f;
};
```

## 2. Add to `GameObject`

```cpp
bool hasHealth = false;
HealthComponent health;
```

## 3. Add Inspector creation and fields

In the `Add Component` popup:

```cpp
if (!selectedObject->hasHealth &&
    ImGui::MenuItem("Health")) {
    selectedObject->hasHealth = true;
    sceneDirty = true;
}
```

In the component section:

```cpp
if (ImGui::DragFloat(
        "Health",
        &selectedObject->health.health,
        1.0f, 0.0f, 100000.0f, "%.1f")) {
    sceneDirty = true;
}
```

## 4. Add serialization

In `SceneSerializer::Save`, emit the component only when `hasHealth` is true.
In `ReadComponents`, require an object, validate types/ranges, and set
`hasHealth = true`.

## 5. Update copy paths

Copy the flag and value whenever a GameObject is duplicated or copied.

## 6. Add tests

Test round-trip save/load and invalid component values.
