# Scene serialization

`SceneSerializer::Save` writes current scene JSON. `SceneSerializer::Load`
parses into a temporary `Scene` and only replaces the destination after validation.

## Document format

```json
{
  "version": 3,
  "name": "Untitled",
  "objects": []
}
```

## Object format

```json
{
  "id": 1,
  "name": "Cube",
  "type": "Cube",
  "transform": {
    "position": [0, 0, 0],
    "rotation": [0, 0, 0],
    "scale": [1, 1, 1]
  },
  "components": {}
}
```

## Load versions

Save writes version `3`. Load accepts versions `1`, `2`, and `3`.

```mermaid
flowchart TD
    A[Read JSON] --> B[Validate document]
    B --> C[Create temporary Scene]
    C --> D[Validate and add objects]
    D --> E{Valid?}
    E -->|Yes| F[Replace destination Scene]
    E -->|No| G[Return error and preserve scene]
```

## Script component

```json
"script": {
  "enabled": true,
  "sourcePath": "Scripts/player.lua",
  "source": "function update(dt) end"
}
```

File-backed scripts are loaded from `sourcePath` at Play start. The embedded
source remains in the JSON for compatibility.
