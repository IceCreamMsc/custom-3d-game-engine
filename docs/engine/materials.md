# Materials

The engine does not currently expose a material asset or material resource class.

## Mesh tint

The only color surface setting is `MeshRendererComponent.tint`. It is serialized
as RGBA bytes and used to identify the primitive's intended rendering color in
the editor, but the current primitive drawing path does not bind a material.

## Shadow fields

`castShadows` and `receiveShadows` are stored and editable but are not consumed
by a shadow pipeline.

## Status

Custom materials, textures, shaders, shaders assets, and PBR pipeline settings
require source implementation and are not currently verified features.
