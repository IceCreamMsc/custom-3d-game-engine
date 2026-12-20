# Lua Examples

## Move forward

```lua
function update(dt)
    if input.is_down("W") then
        game.translate(0, 0, -5 * dt)
    end
end
```

## Rotate once

```lua
function update(dt)
    if input.was_pressed("SPACE") then
        local x, y, z = game.get_rotation()
        game.set_rotation(x, y + 15, z)
    end
end
```

## Initialize and move

```lua
function start()
    game.set_position(0, 1, 0)
    print("Mover started")
end

function update(dt)
    if input.is_down("D") then
        game.translate(4 * dt, 0, 0)
    end
end
```

## Read state

```lua
function update(dt)
    local x, y, z = game.get_position()
    local rx, ry, rz = game.get_rotation()
    local sx, sy, sz = game.get_scale()

    if y < -10 then
        game.set_position(x, 0, z)
    end
end
```
