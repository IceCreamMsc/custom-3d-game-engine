# Lua Input

## `input.is_down(key)`

Returns `true` if the supported key is held.

```lua
if input.is_down("W") then
    game.translate(0, 0, -5)
end
```

## `input.was_pressed(key)`

Returns `true` if the key was pressed this frame.

```lua
if input.was_pressed("SPACE") then
    game.set_rotation(0, 90, 0)
end
```

## Supported keys

| Name | Key |
|---|---|
| `W`, `A`, `S`, `D` | Movement keys |
| `SPACE` | Space |
| `SHIFT` | Left or right Shift |
| `CTRL` | Left or right Control |
| `UP`, `DOWN`, `LEFT`, `RIGHT` | Arrow keys |
| `ENTER` | Enter |
| `ESCAPE` | Escape |

Names are case-sensitive and unknown names return false.
