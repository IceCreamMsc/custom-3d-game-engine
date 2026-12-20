# Audio

## Status

The engine has no audio subsystem. No audio devices, audio components, audio
assets, or Lua audio APIs are implemented.

## Verified dependencies

Raylib is linked, and its libraries are present, but the application does not
initialize or expose audio playback in the source.

Implementing audio would require Raylib audio initialization or another backend,
resource ownership, scene serialization fields, Inspector controls, and optional
Lua bindings.
