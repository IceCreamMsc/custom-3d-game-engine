# Script Events

The Lua integration exposes lifecycle callbacks rather than an event subscription
system.

## Implemented callbacks

| Callback | When |
|---|---|
| `start()` | Script starts in Play mode |
| `update(dt)` | Every unpaused frame |

## Missing event features

No engine callbacks currently exist for:

- Object creation or destruction
- Scene load or save
- Component enable or disable
- Collision enter, stay, or exit
- Trigger enter or exit
- Mouse and Raylib input beyond named keyboard queries
- Scene camera changes

Implementing events requires C++ registration and Lua lifecycle dispatch.
