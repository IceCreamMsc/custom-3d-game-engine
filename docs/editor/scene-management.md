# Scene Management

## New scene

**File > New Scene** replaces the scene with `Untitled` and clears the object
selection. If the scene is dirty, the application asks to save or discard before
continuing.

## Open scene

**File > Open Scene** accepts a project-relative or absolute JSON path.

The default opened path is `Assets/Scenes/Untitled.scene.json`.

## Save scene

`Ctrl+S` saves to the current scene path, or `Assets/Scenes/Untitled.scene.json`
if no path is set.

## Save As

**File > Save Scene As** writes to a supplied project-relative or absolute path.

## Loading safety

A failed load leaves the existing scene unchanged.
