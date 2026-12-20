# Scene Serialization

Scene files use JSON and are implemented by `SceneSerializer`.

## Versions

| Version | Status |
|---:|---|
| 1 | Loadable legacy format |
| 2 | Loadable, documented by README |
| 3 | Current save format |

The save implementation always writes version `3`.

## Top level

```json
{
  "version": 3,
  "name": "Scene name",
  "objects": []
}
```

## Object

```json
{
  "id": 1,
  "name": "Cube",
  "type": "Cube",
  "transform": {
    "position": [0.0, 0.0, 0.0],
    "rotation": [0.0, 0.0, 0.0],
    "scale": [1.0, 1.0, 1.0]
  },
  "components": {}
}
```

## Failure behavior

Loading parses into a temporary `Scene`. If validation fails, the caller's
existing scene is not replaced.
