# FAQ

## Does the engine support physics?

Not yet. Rigid Body and Collider components store values and draw visual guides.

## Does the engine render through a scene camera?

No. The scene camera component is stored and configured but the viewport uses
the editor camera.

## Can Lua create other objects?

No. The Lua API can manipulate only the object attached to the script instance.

## Can Lua read components?

No. It cannot read or modify components in the current binding.

## Is undo/redo implemented?

No. Menu entries are disabled.

## Can scripts access the filesystem?

No. `dofile`, `loadfile`, `require`, package, I/O, OS, and debug libraries are not
exposed through runtime setup.
