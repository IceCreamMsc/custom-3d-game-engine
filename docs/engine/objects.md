# Objects

`GameObject` is the only runtime scene entity class. It is a plain C++ aggregate
with an ID, name, type, transform, component flags, and component data.

## Object types

| Enum | Editor behavior |
|---|---|
| `Empty` | No primitive mesh, axis indicator in viewport |
| `Cube` | Cube mesh and Mesh Renderer enabled |
| `Sphere` | Sphere mesh and Mesh Renderer enabled |
| `Plane` | Plane mesh and Mesh Renderer enabled |

## Public fields

```cpp
std::uint64_t id;
std::string name;
ObjectType type;
Transform transform;
bool hasMeshRenderer;
MeshRendererComponent meshRenderer;
bool hasCamera;
CameraComponent camera;
bool hasLight;
LightComponent light;
bool hasRigidBody;
RigidBodyComponent rigidBody;
bool hasCollider;
ColliderComponent collider;
bool hasScript;
ScriptComponent script;
```

## Create and find

```cpp
Engine::Scene scene("Test");
Engine::GameObject& cube =
    scene.CreateObject(Engine::ObjectType::Cube, "Cube");

Engine::GameObject* found = scene.FindObject(cube.id);
```

`CreateObject` automatically enables Mesh Renderer for primitive types.

`RemoveObject` returns `true` only when the ID existed.
