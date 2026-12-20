# Lifecycle and execution

## Initialization

At Play start, `ScriptRuntime::Start`:

1. Stops and closes any existing runtime states.
2. Creates one `lua_State` for every enabled script.
3. Registers engine globals and tables.
4. Loads either embedded source or `sourcePath`.
5. Executes the Lua chunk.
6. Calls optional `start()`.

```mermaid
flowchart TD
    A[Play] --> B[Stop existing runtime]
    B --> C[Create Lua state per script]
    C --> D[Register engine API]
    D --> E[Load embedded or file source]
    E --> F[Execute chunk]
    F --> G[Call start]
    G --> H[Call update each frame]
```

## `start()`

Optional. Runs once after the chunk loads.

```lua
function start()
    game.set_position(0, 1, 0)
    print("Mover started")
end
```

If `start` is present but not a function, Play reports a lifecycle error.

## `update(dt)`

Optional. Runs every frame while Play is active and unpaused.

```lua
function update(dt)
    if input.is_down("W") then
        game.translate(0, 0, -5 * dt)
    end
end
```

The application caps `dt` at `0.1`.

## Stop

Stop closes all Lua states and restores the scene snapshot captured before Play.
