# Lua essentials

Lua scripts use Lua 5.4 syntax.

## Variables

```lua
local speed = 5
speed = speed * 2
```

Prefer `local` unless a variable must be available as script-global state.

## Conditions

```lua
if input.is_down("W") then
    game.translate(0, 0, -5)
elseif input.is_down("S") then
    game.translate(0, 0, 5)
end
```

## Loops

```lua
for i = 1, 3 do
    print(i)
end

local count = 0
while count < 3 do
    count = count + 1
end
```

## Tables

```lua
local point = { x = 1, y = 2, z = 3 }
print(point.x, point["y"])
```

## Multiple returns

```lua
local x, y, z = game.get_position()
```

## Comments

```lua
-- Line comment

--[[
Block comment
]]
```
