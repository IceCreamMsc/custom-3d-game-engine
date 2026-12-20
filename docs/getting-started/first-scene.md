# Your First Scene

## Create a scene

1. Choose **File > New Scene**.
2. The application creates a scene named `Untitled`.
3. Use **Create > Cube** to add a Cube.
4. Select the Cube in the World Outliner or viewport.

## Edit the Cube

In the Inspector:

- Set **Position**, **Rotation**, and **Scale**.
- Add a Light, Camera, Rigid Body, or Collider component.
- Edit the component-specific values.

## Attach Lua

1. Right-click the Cube.
2. Choose **Add Lua Script**.
3. The separate `LuaScriptEditor.exe` OS window opens automatically.
4. Enter or keep the generated lifecycle template.

Example:

```lua
function start()
    game.set_position(0, 1, 0)
end

function update(dt)
    if input.is_down("W") then
        game.translate(0, 0, -5 * dt)
    end
end
```

## Save

Press `Ctrl+S` or use **File > Save Scene**. The default path is
`Assets/Scenes/Untitled.scene.json`.

## Run

Press **Play** in the toolbar. Stop restores the scene to the state captured
before Play began.
