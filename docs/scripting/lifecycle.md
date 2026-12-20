# Script Lifecycle

## `start()`

Optional. Called once after the Lua chunk has loaded and executed at Play start.

```lua
function start()
    game.set_position(0, 1, 0)
end
```

If `start` is missing, the runtime continues. If it exists but is not a function,
Play reports an error.

## `update(dt)`

Optional. Called every frame while Play is active and not paused.

```lua
function update(dt)
    if input.is_down("W") then
        game.translate(0, 0, -5 * dt)
    end
end
```

`dt` is Raylib frame time capped at 0.1 seconds by the application.

## Lifecycle errors

The runtime stops Play-style execution and reports:

- Non-function `start`
- Non-function `update`
- Lua runtime exceptions
- Instruction-limit errors

The application pauses on update errors. Start errors restore the edit scene.
