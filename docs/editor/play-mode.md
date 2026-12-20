# Play Mode

## Start

Click **Play**. The application:

1. Copies the current scene as `editSceneBackup`.
2. Creates `ScriptRuntime`.
3. Opens a Lua state for every enabled script.
4. Executes each script's optional `start()` function.
5. Marks the editor as Playing.

If a script fails to start, the runtime is cleared and the backup scene is restored.

## Update

While unpaused, the runtime calls every script's optional `update(dt)` once per
frame using a delta capped at 0.1 seconds.

## Pause

Pause sets `isPaused` but keeps script runtimes and scene state alive.

## Stop

Stop closes Lua states and replaces the play scene with the exact edit snapshot.
Changes made to scene objects while playing are not automatically saved.
