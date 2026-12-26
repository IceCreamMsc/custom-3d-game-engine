# Game and input API

## `game` table

| Lua call | Parameters | Returns |
|---|---|---|
| `game.get_position()` | none | `x, y, z` |
| `game.set_position(x, y, z)` | three finite numbers | none |
| `game.translate(x, y, z)` | three finite numbers | none |
| `game.get_rotation()` | none | `x, y, z` degrees |
| `game.set_rotation(x, y, z)` | three finite numbers | none |
| `game.get_scale()` | none | `x, y, z` |
| `game.set_scale(x, y, z)` | three finite numbers | none |
| `game.NewVector3` | three finite numbers | none |


All three arguments must be Lua numbers that convert to finite `float` values.

```lua
local x, y, z = game.get_position()
game.set_position(x, y + 1, z)
game.translate(1, 0, 0)
```

## Object scope

Every function acts on the object attached to the script instance. Lua cannot
look up or modify an unrelated object by name or ID.

## `input` table

| Lua call | Parameter | Return |
|---|---|---|
| `input.is_down(key)` | key name | boolean |
| `input.was_pressed(key)` | key name | boolean |
| `input.was_released(key)` | key name | boolean |


```text
W A S D SPACE SHIFT CTRL UP DOWN LEFT RIGHT ENTER ESCAPE
```

Names are case-sensitive.

```lua
if input.is_down("SHIFT") and input.is_down("W") then
    game.translate(0, 0, -10)
end

if input.was_pressed("SPACE") then
    game.set_rotation(0, 90, 0)
end

if input.was_released("SPACE") then
    game.set_rotation(2,0,2)
end
```

## `print`

The engine overrides Lua `print` to append tab-separated values to Console and
Output Log.
