# Lua Basics

## Values

Lua values include `nil`, booleans, numbers, strings, tables, functions, and
userdata/thread types. Scripts mainly use booleans, numbers, strings, tables,
and functions.

## Variables

```lua
local speed = 5
speed = speed * 2
name = "example" -- global; local is recommended
```

Use `local` for values that should not leak into the Lua global environment.

## Conditions

```lua
if input.is_down("W") then
    game.translate(0, 0, -5)
elseif input.is_down("S") then
    game.translate(0, 0, 5)
else
    -- No movement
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
