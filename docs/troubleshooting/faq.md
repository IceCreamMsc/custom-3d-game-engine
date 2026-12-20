# FAQ

## Does the engine support physics?

No active physics solver or collision callbacks are implemented.

## Can scene cameras replace the viewport camera?

No. Scene Camera components are serialized data; the viewport uses the editor
camera.

## Can Lua access other objects?

No. Lua APIs operate on the script's attached object.

## Can Lua access components?

No component object or property API is currently registered.

## Can Lua access the filesystem or modules?

No. File, OS, package/module-loading, and debug libraries are restricted.

## Are undo/redo implemented?

No. Their menu entries are disabled placeholders.
