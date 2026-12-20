# Adding a Component

## 1. Declare data

Add a struct to `Engine/Scene/Scene.h`.

```cpp
struct HealthComponent {
    bool enabled = true;
    float health = 100.0f;
};
```

## 2. Add the GameObject field

```cpp
bool hasHealth = false;
HealthComponent health;
```

## 3. Add creation UI

In the Inspector `Add Component` popup:

```cpp
if (!selectedObject->hasHealth && ImGui::MenuItem("Health")) {
    selectedObject->hasHealth = true;
    sceneDirty = true;
}
```

## 4. Draw Inspector properties

Use DragFloat and Checkbox controls, then set `sceneDirty`.

## 5. Add serialization

Add save/load keys and finite-range validation.

## 6. Add runtime behavior

Runtime behavior has no generic callback; update C++ systems or ScriptRuntime
explicitly.
