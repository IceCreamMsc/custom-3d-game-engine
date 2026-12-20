# Lua Object API

Every lifecycle callback operates on the Lua instance's attached `GameObject`.

The script has no API to select or reference a different object by ID or name.

## Position

### `game.get_position()`

Returns `x, y, z`.

```lua
local x, y, z = game.get_position()
print(x, y, z)
```

### `game.set_position(x, y, z)`

Sets world position. All three parameters must be finite Lua numbers.

```lua
game.set_position(0, 2, 0)
```

### `game.translate(x, y, z)`

Adds a world-space offset.

```lua
game.translate(1, 0, 0)
```

## Rotation

### `game.get_rotation()`

Returns `x, y, z` degrees.

### `game.set_rotation(x, y, z)`

Sets Euler-style degrees.

```lua
game.set_rotation(0, 90, 0)
```

## Scale

### `game.get_scale()`

Returns `x, y, z`.

### `game.set_scale(x, y, z)`

Sets per-axis scale.

```lua
game.set_scale(1, 2, 1)
```
