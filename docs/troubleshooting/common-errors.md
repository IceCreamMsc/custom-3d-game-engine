# Common Errors

## Executable cannot find fonts or scene

Run the executable from the repository root. The application looks for
`Assets/Fonts/JetBrainsMono-Regular.ttf` and uses project-relative scene paths.

## Script not attached

Use an object's right-click menu **Add Lua Script**, or use **Attach to Selected**
from a file-backed script. Embedded scripts attach through the hierarchy child.

## Script changes disappear after Stop

This is expected. Play mode restores the edit scene snapshot. Script changes
made during Play are not saved to the scene.

## Preferences are not remembered

Confirm the platform preferences path is writable. Windows uses
`%APPDATA%\Custom3DGameEngine\editor-settings.json`.
