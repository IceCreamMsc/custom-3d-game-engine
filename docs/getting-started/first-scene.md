# Your first scene

## Create an object

1. Open **Create** in the menu bar.
2. Select **Cube**.
3. Click the Cube in the World Outliner or Scene View.
4. Edit Position, Rotation, and Scale in the Inspector.

Cube creation enables a Mesh Renderer component automatically.

## Attach Lua

Right-click the object and choose **Add Lua Script**.

The center workspace switches to the Lua Script tab and opens or creates a script
document.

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

Use **File > Save Scene** or `Ctrl+S`. The default path is:

```text
Assets/Scenes/Untitled.scene.json
```

## Play

Press **Play**. Stop restores the scene snapshot captured when Play began.
