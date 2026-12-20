# Objects and transforms

## `GameObject`

`GameObject` is a plain C++ structure, not a polymorphic entity class.

```cpp
struct GameObject {
    std::uint64_t id = 0;
    std::string name;
    ObjectType type = ObjectType::Empty;
    Transform transform;
    bool hasMeshRenderer = false;
    // Additional component flags and values
};
```

Object types:

| Type | Behavior |
|---|---|
| Empty | No primitive mesh |
| Cube | Cube primitive and Mesh Renderer |
| Sphere | Sphere primitive and Mesh Renderer |
| Plane | Plane primitive and Mesh Renderer |

## Scene methods

```cpp
Scene scene("Test");
GameObject& cube =
    scene.CreateObject(ObjectType::Cube, "Cube");

GameObject* found = scene.FindObject(cube.id);
bool removed = scene.RemoveObject(cube.id);
```

`CreateObject` throws `std::overflow_error` if object IDs exhaust.
`AddObject` rejects ID `0`, duplicate IDs, and the maximum ID.

## Transform

```cpp
struct Transform {
    Vector3 position{0, 0, 0};
    Vector3 rotation{0, 0, 0};
    Vector3 scale{1, 1, 1};
};
```

- Position is world position.
- Rotation is Euler degrees.
- Scale is per-axis scale.

The scale gizmo clamps components to at least `0.01`.
