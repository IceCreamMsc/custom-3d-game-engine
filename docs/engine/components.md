# Components

The engine stores components directly in `GameObject`. It does not use a component
base class or runtime registry.

## Available components

| Component | Flag | Storage |
|---|---|---|
| Mesh Renderer | `hasMeshRenderer` | Tint, cast/receive shadows |
| Camera | `hasCamera` | FOV, near/far clips, primary |
| Light | `hasLight` | Type, color, intensity, range, cones |
| Rigid Body | `hasRigidBody` | Mass, gravity, damping, kinematic |
| Collider | `hasCollider` | Shape, center, size/radius/height, trigger |
| Lua Script | `hasScript` | Enabled, source path, source |

## Mesh Renderer

Controls tint and shadow flags, but the current rendering path does not apply
materials or shadow data.

## Camera

Scene camera fields are serialized and editable. They do not replace the editor
camera used to render the viewport.

## Light

Selected lights draw markers and range guides. The values do not affect the
current primitive material rendering.

## Rigid Body

No physics solver steps these values.

## Collider

Box, Sphere, and Capsule fields are stored and drawn as wires. No collision
resolution or trigger events are implemented.
