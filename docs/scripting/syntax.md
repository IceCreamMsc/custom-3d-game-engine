# Lua Syntax

## Functions

```lua
local function move(distance)
    game.translate(distance, 0, 0)
end

function start()
    move(1)
end
```

## Multiple returns

The engine's getter functions return three Lua numbers:

```lua
local x, y, z = game.get_position()
```

## Comments

```lua
-- This is a line comment

--[[
This is a block comment
]]
```

## Operators

Lua supports arithmetic, comparison, and logical operators. The engine examples
primarily use `+`, `-`, `*`, `/`, `==`, `~=`, `and`, `or`, and `not`.

## Engine chunk names

Syntax validation prefixes a scene source name or file path with `@` for Lua
diagnostics. Lua parse errors include the chunk name and source line.
