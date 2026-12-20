# Transforms

`Transform` contains:

```cpp
struct Transform {
    Vector3 position{0.0f, 0.0f, 0.0f};
    Vector3 rotation{0.0f, 0.0f, 0.0f};
    Vector3 scale{1.0f, 1.0f, 1.0f};
};
```

## Position

World-space position used by rendering and Lua `game` APIs.

## Rotation

Euler-style degrees. Lua `get_rotation` and `set_rotation` expose the same
stored vector.

## Scale

Per-axis scale. Lua `get_scale` and `set_scale` expose the same stored vector.

## Gizmo actions

- Translate changes `position`.
- Rotate changes `rotation`.
- Scale changes `scale` to a minimum of `0.01`.

Grid snapping rounds translated components to whole units.
Angle snapping rounds rotation components to multiples of 15 degrees.
