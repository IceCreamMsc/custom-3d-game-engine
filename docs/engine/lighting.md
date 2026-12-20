# Lighting

`LightComponent` supports three types:

| Type | Additional controls |
|---|---|
| `Directional` | Color, intensity |
| `Point` | Color, intensity, range |
| `Spot` | Color, intensity, range, inner and outer cone angles |

## Fields

| Field | Default |
|---|---:|
| enabled | true |
| color | `(255, 244, 220, 255)` |
| intensity | 1 |
| range | 10 |
| inner cone | 20 degrees |
| outer cone | 35 degrees |

## Validation

Scene loading rejects:

- Negative intensity.
- Range at or below zero.
- Inner angle below zero.
- Outer angle above 90 degrees.
- Inner angle greater than outer angle.

## Limitation

No lighting engine applies these values to materials or shadows. Selected lights
display a marker and range guides in the viewport.
