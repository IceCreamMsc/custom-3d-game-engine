# Runtime Errors

## Script start failed

The runtime cannot start a script if:

- A file-backed script path cannot be opened.
- Lua source cannot compile.
- Chunk execution fails.
- `start()` is not a function.
- The instruction limit is exceeded.

## Script runtime error

Update errors pause Play mode. Inspect the status and Output Log for Lua errors.

## Scene open failed

The scene JSON must be an object at a supported version with valid objects and
component fields.
