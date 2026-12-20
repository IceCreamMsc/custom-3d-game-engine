# Lua API Reference

To add new Lua functions, read
[Extending the Lua API](../../scripting/extending-lua-api.md).

Lua scripts are executed by `Engine::ScriptRuntime`.

## Globals

| Name | Kind |
|---|---|
| `print` | Engine-overridden global |
| `game` | Table |
| `input` | Table |

Standard Lua table, string, math, UTF-8, and base functions are not fully listed
here; only engine-specific APIs and exclusions are authoritative in this manual.

## `print(...)`

Writes all arguments to the editor Console and Output Log.

```lua
print("message", value)
```

Arguments are converted with Lua `luaL_tolstring`; adjacent arguments are
separated by a tab.

## `game`

| Function | Parameters | Returns |
|---|---|---|
| `game.get_position()` | none | `number, number, number` |
| `game.set_position(x, y, z)` | three finite numbers | none |
| `game.translate(x, y, z)` | three finite numbers | none |
| `game.get_rotation()` | none | `number, number, number` |
| `game.set_rotation(x, y, z)` | three finite numbers | none |
| `game.get_scale()` | none | `number, number, number` |
| `game.set_scale(x, y, z)` | three finite numbers | none |

Return order is X, Y, Z. Position and scale use `float` backing values, while Lua
returns Lua numbers.

## `input`

| Function | Parameters | Returns |
|---|---|---|
| `input.is_down(key)` | string | boolean |
| `input.was_pressed(key)` | string | boolean |

Supported key names:

```text
W A S D SPACE SHIFT CTRL UP DOWN LEFT RIGHT ENTER ESCAPE
```

Unknown names and non-string arguments produce false or an argument error.

## Lifecycle functions

These are not called by the engine unless the script declares them.

| Function | Parameters |
|---|---|
| `start()` | none |
| `update(dt)` | finite frame delta |
