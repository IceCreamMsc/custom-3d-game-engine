# Lua API reference

## `game`

### `game.get_position`

**Syntax**

```lua
local x, y, z = game.get_position()
```

**Returns:** three Lua numbers in X/Y/Z order.

**Scope:** the object attached to the current Lua state.

### `game.set_position`

**Syntax**

```lua
game.set_position(x, y, z)
```

**Parameters**

| Name | Type | Requirement |
|---|---|---|
| `x` | number | finite |
| `y` | number | finite |
| `z` | number | finite |

### `game.translate`

```lua
game.translate(x, y, z)
```

Adds each component to the object's position.

### `game.get_rotation`

```lua
local x, y, z = game.get_rotation()
```

Returns Euler degrees in X/Y/Z order.

### `game.set_rotation`

```lua
game.set_rotation(x, y, z)
```

Sets Euler degrees. It does not normalize or clamp values.

### `game.get_scale`

```lua
local x, y, z = game.get_scale()
```

### `game.set_scale`

```lua
game.set_scale(x, y, z)
```

## `input`

### `input.is_down`

```lua
local held = input.is_down("W")
```

Returns whether the named key is currently held.

### `input.was_pressed`

```lua
local pressed = input.was_pressed("SPACE")
```

Returns whether the key was pressed this frame.

Supported names:

```text
W A S D SPACE SHIFT CTRL UP DOWN LEFT RIGHT ENTER ESCAPE
```

## `print`

```lua
print(...)
```

Writes tab-separated values to Console and Output Log.

## `new_vector3`

```lua
local x, y, z = new_vector3(x, y, z)
```

Creates a 3D vector. Useful for positions, rotations, scales, and directions.

### `new_vector3(x, y, z)`

```lua
local x, y, z = new_vector3(0.0, 0.0, 0.0)
```

Sets the vector components.

```lua
local x, y, z = new_vector3(1.0, 0.0, 0.0)
```

Sets a forward direction vector.

**Returns:** three Lua numbers in X/Y/Z order.

## `object`

### `object.find_object()`

```lua
local id = object.find_object()
```

Returns the ID of the current attached object.

**Returns:** a Lua number (the object's unique ID).

### `object.find_object(id)`

```lua
local id = object.find_object(42)
```

Searches the scene for an object by its ID.

**Parameters:**
| Name | Type | Requirement |
|---|---|---|
| `id` | number | - |

**Returns:** a Lua number (the found object's ID), or `nil` if not found.

### `object.get_object_name()`

```lua
local name = object.get_object_name()
```

Returns the name of the current attached object.

**Returns:** a Lua string.

### `object.set_object_name(name)`

```lua
object.set_object_name("MyObject")
```

Sets the name of the current attached object.

**Parameters:**
| Name | Type | Requirement |
|---|---|---|
| `name` | string | - |

### `object.get_object_type()`

```lua
local type = object.get_object_type()
```

Returns the type of the current attached object as a string ("Empty", "Cube", "Sphere", "Plane").

**Returns:** a Lua string.

### `object.set_object_type(type)`

```lua
object.set_object_type("Cube")
```

Sets the type of the current attached object.

**Parameters:**
| Name | Type | Requirement |
|---|---|---|
| `type` | string | One of: "Empty", "Cube", "Sphere", "Plane" |

### `object.has_mesh_renderer()`

```lua
local hasMR = object.has_mesh_renderer()
```

Returns whether the current attached object has a Mesh Renderer component.

**Returns:** a Lua boolean.

### `object.has_camera()`

```lua
local hasCam = object.has_camera()
```

Returns whether the current attached object has a Camera component.

**Returns:** a Lua boolean.

### `object.has_light()`

```lua
local hasLight = object.has_light()
```

Returns whether the current attached object has a Light component.

**Returns:** a Lua boolean.

### `object.has_rigid_body()`

```lua
local hasRB = object.has_rigid_body()
```

Returns whether the current attached object has a Rigid Body component.

**Returns:** a Lua boolean.

### `object.has_collider()`

```lua
local hasCol = object.has_collider()
```

Returns whether the current attached object has a Collider component.

**Returns:** a Lua boolean.

## `vector4`

```lua
local r, g, b, a = vector4(r, g, b, a)
```

Creates an RGBA color vector. Each component should be a finite number.

**Returns:** four Lua numbers in R/G/B/A order.

### `vector4(r, g, b, a)`

```lua
local r, g, b, a = vector4(1.0, 0.5, 0.0, 1.0)
```

Sets red, green, blue, and alpha components.

### `vector4(r, g, b, a)`

```lua
local r, g, b, a = vector4(0.5, 0.5, 0.5, 0.8)
```

## Lifecycle

These functions are script callbacks, not exported globals:

```lua
function start() end
function update(dt) end
```
