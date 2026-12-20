# Components

Components are stored directly inside `GameObject`; the engine does not use an
entity/component registration system or virtual component base class.

## Available components

| Component | Flag | Data |
|---|---|---|
| Mesh Renderer | `hasMeshRenderer` | Enabled, tint, shadow flags |
| Camera | `hasCamera` | Enabled, primary, FOV, clip planes |
| Light | `hasLight` | Enabled, type, color, intensity, range, cones |
| Rigid Body | `hasRigidBody` | Enabled, kinematic, gravity, mass, damping |
| Collider | `hasCollider` | Enabled, shape, center, size/radius/height, trigger |
| Lua Script | `hasScript` | Enabled, source path, source text |

## Inspector behavior

The Inspector adds components by setting both `has*` and leaving the default
component values untouched. Context menus remove components by clearing `has*`.

## Current implementation status

Only Mesh Renderer, camera settings, light settings, rigid-body settings, collider
settings, and Lua script data are represented. Physics integration and scene
camera rendering are unavailable.
