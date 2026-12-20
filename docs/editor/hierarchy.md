# World Outliner

The World Outliner contains a scene root and a row for every `GameObject`.

## Object rows

Each row displays:

- An object icon based on type.
- The object name.
- Selection state.
- An expandable branch when a Lua script is attached.

## Select and rename

- Click a row to select it.
- Right-click for **Rename**, **Add Lua Script**, **Open Lua Script**, **Remove Lua Script**, **Duplicate**, and **Delete**.
- Press `F2` to rename the selected object.

## Script children

If `hasScript` is true, the object row contains a Lua child row. The child label
uses the script filename when `script.sourcePath` is set, or `Lua Script` for an
embedded script.

Right-click or click the child to open the Lua Script Editor.
