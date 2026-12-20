# Lua Scripting Errors

## `script exceeded the instruction limit`

The script executed more than 200,000 instructions during callback execution.
Break long loops into smaller work or remove infinite loops.

## `game.* expects three finite numbers`

Set-position, translate, set-rotation, and set-scale require exactly three Lua
numbers that represent finite values.

## `input.is_down expects a key name`

Pass a string key name.

## Script lifecycle member is not a function

If `start` or `update` exists and is not a Lua function, the runtime reports an error.

## Missing file

File-backed scripts are loaded from `sourcePath` at runtime start. Embedded source
is used when `sourcePath` is empty.
