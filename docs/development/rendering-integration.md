# Rendering Integration

Rendering object drawing is implemented in application-local helpers, not a
rendering subsystem interface.

To add a primitive or custom render:

1. Add object type or component state.
2. Update `DrawSceneObject`.
3. Update viewport picking.
4. Add Inspector properties.
5. Add serialization.

The current 3D frame begins in `BeginMode3D(camera)` and uses Raylib primitives.
