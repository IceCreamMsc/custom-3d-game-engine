# Lua Debugging

The Lua editor runs as a separate OS window backed by
`Builds/LuaScriptEditor.exe`. Changes are saved directly to the selected `.lua`
file from that window.

## Syntax check

Use **Check** in the Lua editor toolbar. Valid syntax reports `Syntax is valid.`
Invalid syntax reports the Lua parser error and marks a source line when available.

## Print

The Lua `print(...)` global forwards values to the Console and Output Log.
Arguments are separated by tabs.

```lua
print("position", x, y, z)
```

## Reload

For a file-backed document, **Reload** replaces the editor text with disk content.
Embedded scene scripts cannot be reloaded from disk.

## Runtime logs

Lua print output is prefixed with `[Lua]`. Start/update failures update the status
and editor log.

## Instruction limit

If a script uses more than 200,000 instructions during callback execution, it
returns `script exceeded the instruction limit`.
