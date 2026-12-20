# Debugging Lua scripts

## In-editor tools

The Lua Script tab provides:

- Save and Save As
- Reload for file-backed scripts
- Syntax Check
- Smart completions
- API reference context
- Dirty-tab indicators

Use `Ctrl+S` to save the active script.

## Syntax diagnostics

```lua
function update(dt)
    local = 1
end
```

This is invalid Lua and produces an error from `luaL_loadbuffer`.

## Runtime logs

`print(...)` is routed to the editor Console and Output Log. Arguments are
separated with tabs.

```lua
local x, y, z = game.get_position()
print("position", x, y, z)
```

## Instruction limit

Every lifecycle call has a 200,000-instruction budget. Infinite loops fail with:

```text
script exceeded the instruction limit
```

## Reload behavior

Reload replaces editor text from disk for file-backed documents. Embedded scene
scripts cannot reload from disk. Stop and Play recreate Lua states.
