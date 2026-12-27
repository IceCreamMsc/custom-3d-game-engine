# Game and input API

## `game` table

| Lua call | Parameters | Returns |
|---|---|---|
| `game.get_position()` | none | `x, y, z` |
| `game.set_position(x, y, z)` | three finite numbers | none |
| `game.translate(x, y, z)` | three finite numbers | none |
| `game.get_rotation()` | none | `x, y, z` degrees |
| `game.set_rotation(x, y, z)` | three finite numbers | none |
| `game.get_scale()` | none | `x, y, z` |
| `game.set_scale(x, y, z)` | three finite numbers | none |
| `game.NewVector3` | three finite numbers | none |


All three arguments must be Lua numbers that convert to finite `float` values.

```lua
local x, y, z = game.get_position()
game.set_position(x, y + 1, z)
game.translate(1, 0, 0)
```

## Object scope

Every function acts on the object attached to the script instance. Lua cannot
look up or modify an unrelated object by name or ID.

### `object.find_object()`

```lua
local id = object.find_object()
```

Returns the ID of the current attached object.

### `object.find_object(id)`

```lua
local id = object.find_object(42)
```

Searches the scene for an object by its ID.

| Lua call | Parameters | Returns |
|---|---|---|
| `object.find_object()` | none | `id` |
| `object.find_object(id)` | object ID | `id` or `nil` |

### `object.get_object_name()`

| Lua call | Parameters | Returns |
|---|---|---|
| `object.get_object_name()` | none | `name` |

### `object.set_object_name(name)`

| Lua call | Parameters | Returns |
|---|---|---|
| `object.set_object_name("name")` | string | none |

### `object.get_object_type()`

| Lua call | Parameters | Returns |
|---|---|---|
| `object.get_object_type()` | none | `type` string |

### `object.set_object_type(type)`

| Lua call | Parameters | Returns |
|---|---|---|
| `object.set_object_type("Cube")` | string ("Empty"|"Cube"|"Sphere"|"Plane") | none |

### `object.has_mesh_renderer()`

| Lua call | Parameters | Returns |
|---|---|---|
| `object.has_mesh_renderer()` | none | `boolean` |

### `object.has_camera()`

| Lua call | Parameters | Returns |
|---|---|---|
| `object.has_camera()` | none | `boolean` |

### `object.has_light()`

| Lua call | Parameters | Returns |
|---|---|---|
| `object.has_light()` | none | `boolean` |

### `object.has_rigid_body()`

| Lua call | Parameters | Returns |
|---|---|---|
| `object.has_rigid_body()` | none | `boolean` |

### `object.has_collider()`

| Lua call | Parameters | Returns |
|---|---|---|
| `object.has_collider()` | none | `boolean` |

### Object properties API

The following functions are available on the `object` Lua table, providing access to object properties such as health, script, tag, layer, visibility, and physics properties.

| Lua call | Parameters | Returns |
|---|---|---|
| `object.has_script()` | none | `boolean` |
| `object.has_health()` | none | `boolean` |
| `object.get_health()` | none | `number` |
| `object.set_health(value)` | number | none |
| `object.get_script()` | none | `{enabled: boolean, source: string}` |
| `object.set_script(source)` | string or table | none |
| `object.get_tag()` | none | `string` |
| `object.set_tag(name)` | string | none |
| `object.get_layer()` | none | `number` |
| `object.set_layer(index)` | number | none |
| `object.get_active()` | none | `boolean` |
| `object.set_active(state)` | boolean | none |
| `object.get_visible()` | none | `boolean` |
| `object.set_visible(state)` | boolean | none |
| `object.get_enabled()` | none | `boolean` |
| `object.set_enabled(state)` | boolean | none |
| `object.get_static()` | none | `boolean` |
| `object.set_static(state)` | boolean | none |
| `object.get_kinematic()` | none | `boolean` |
| `object.set_kinematic(state)` | boolean | none |
| `object.get_mass()` | none | `number` |
| `object.set_mass(value)` | number | none |
| `object.get_friction()` | none | `number` |
| `object.set_friction(value)` | number | none |
| `object.get_bounciness()` | none | `number` |
| `object.set_bounciness(value)` | number | none |
| `object.get_gravity()` | none | `number` |
| `object.set_gravity(value)` | number | none |
| `object.get_trigger()` | none | `boolean` |
| `object.set_trigger(state)` | boolean | none |

Lua usage example:

```lua
function start()
    -- Check if object has a script
    if object.has_script then
        local script = object.get_script()
        print("Script enabled:", script.enabled)
    end

    -- Set health
    object.set_health(75)
    local health = object.get_health()

    -- Modify physics properties
    object.set_mass(1.5)
    object.set_friction(0.3)
    object.set_gravity(9.81)

    -- Set tag and enable script
    object.set_tag("Enemy")
    object.set_enabled(true)
end
```

## `input` table

| Lua call | Parameter | Return |
|---|---|---|
| `input.is_down(key)` | key name | boolean |
| `input.was_pressed(key)` | key name | boolean |
| `input.was_released(key)` | key name | boolean |


```text
W A S D SPACE SHIFT CTRL UP DOWN LEFT RIGHT ENTER ESCAPE
```

Names are case-sensitive.

```lua
if input.is_down("SHIFT") and input.is_down("W") then
    game.translate(0, 0, -10)
end

if input.was_pressed("SPACE") then
    game.set_rotation(0, 90, 0)
end

if input.was_released("SPACE") then
    game.set_rotation(2,0,2)
end
```

## `print`

The engine overrides Lua `print` to append tab-separated values to Console and
Output Log.
