# Project browser

The bottom Content Browser uses the process working directory as the project
root. It provides list/grid display and folder navigation.

## Supported actions

- Back, forward, and parent navigation
- Folder search
- Folder creation
- Lua script creation
- `.scene.json` opening
- `.lua` opening
- Copy project-relative path
- Copy one regular file into the current folder

The Import action copies an existing file; it is not an asset importer or
asset-database system.

## Lua Script tab

When a script opens, the center workspace switches to `Lua Script`. Saving,
reload, syntax check, completion, and undo/redo are performed by this tab.
