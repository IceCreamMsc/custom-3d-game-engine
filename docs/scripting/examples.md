# Lua examples

## Move with the keyboard

```lua
function update(dt)
    if input.is_down("W") then
        game.translate(0, 0, -5 * dt)
    end
    if input.is_down("S") then
        game.translate(0, 0, 5 * dt)
    end
end
```

## Jump or rotate once

```lua
function update(dt)
    if input.was_pressed("SPACE") then
        local x, y, z = game.get_position()
        game.set_position(x, y + 2, z)
    end
end
```

## Initialize position

```lua
function start()
    game.set_position(0, 1, 0)
    game.set_scale(1, 1, 1)
    print("Mover started")
end
```

## Snap to a height

```lua
function update(dt)
    local x, y, z = game.get_position()
    if y < 0 then
        game.set_position(x, 0, z)
    end
end
```
