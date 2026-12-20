# Registering Components

The engine does not have runtime component registration. Component availability
is hard-coded in:

- `Scene.h`
- Inspector add/remove code
- `SceneSerializer.cpp`
- Object copy/duplicate code
- Optional Lua binding code

A complete registration therefore requires updating every relevant surface.
There is no central registry API.
