# Serialization Integration

## Save

In `SceneSerializer::Save`, build a component JSON object and only include the
component when `GameObject::has...` is true.

## Load

In `ReadComponents`, verify that:

- The component is an object.
- Required fields exist.
- Types and numeric ranges are valid.
- Invalid components reject the whole scene load.

## Version policy

Save writes version `3`; load accepts versions `1`, `2`, and `3`. Add a version
only if backward-compatible migration is explicitly implemented.
