# Script Components

Lua does not expose component objects or component methods.

The engine stores component data in C++, and Lua can modify only the attached
object's transform through `game`.

## Mesh, Camera, Light, Rigid Body, and Collider

These components cannot be read or edited from Lua in the current binding.

The same is true for object name, object type, Mesh Renderer tint, camera values,
light values, rigid-body values, collider values, and enabled flags.

## Script component

The attached script itself is represented by `ScriptComponent`:

```cpp
struct ScriptComponent {
    bool enabled = true;
    std::string sourcePath;
    std::string source;
};
```

Lua cannot inspect or change `enabled`, `sourcePath`, or `source`.
