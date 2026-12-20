# Physics

## Verified status

Rigid Body and Collider components are implemented as data structures and
serialized inspector fields. There is no active physics engine, collision
resolution, trigger callbacks, rigid-body stepping, or gravity simulation.

## Rigid body fields

- `enabled`
- `kinematic`
- `useGravity`
- `mass`
- `linearDamping`
- `angularDamping`

## Collider fields

- `enabled`
- `shape`: Box, Sphere, Capsule
- `center`
- `size`
- `radius`
- `height`
- `isTrigger`

Selected collider bounds are drawn as viewport wires.

## Implementation required

Adding actual physics requires integrating a solver, stepping simulation in the
frame loop, updating transforms, resolving serialized components, and defining
collision lifecycle callbacks.
