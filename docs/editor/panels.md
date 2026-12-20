# Hierarchy and Inspector

## World Outliner

The scene root contains one row per `GameObject`.

The object row supports:

- Selection
- F2 rename
- Right-click Rename
- Right-click Lua add/open/remove
- Duplicate
- Delete

If `hasScript` is true, the object expands to show a Lua child row. The child
label uses the script filename or `Lua Script` for embedded source.

## Inspector

The Inspector edits:

- Object name
- Object type
- Position
- Rotation
- Scale

Primitive objects are automatically associated with a Mesh Renderer.

## Components

Use **Add Component** to add:

- Mesh Renderer
- Camera
- Light
- Rigid Body
- Collider

Right-click a component header to remove it.
