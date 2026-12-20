# Custom Components

Components are not dynamically registered. A custom component requires source
changes:

1. Add a struct in `Engine/Scene/Scene.h`.
2. Add a `bool has...` flag and component member to `GameObject`.
3. Copy the component during duplication and scene loading.
4. Add Inspector UI.
5. Add JSON save/load support.
6. Add optional Lua bindings and runtime behavior.

Use `RigidBodyComponent` or `ColliderComponent` as the closest existing model.
