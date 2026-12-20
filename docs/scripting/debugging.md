# Lua Debugging

The Lua editor is a tab in the engine's center workspace. It is not a separate
Windows process. Changes are saved directly to the selected `.lua` file.

The in-engine tab provides:

- Ctrl+Space or **Complete** for context-aware completions.
- Prefix filtering after typing `game.`, `input.`, or `math.`.
- Lua API reference context.
- **Check** for parser diagnostics.
- Save, Save As, and Reload.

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
