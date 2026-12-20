# Engine Architecture

```mermaid
flowchart LR
    A[Source/main.cpp] --> B[Application]
    B --> C[Scene]
    B --> D[SceneSerializer]
    B --> E[ScriptRuntime]
    B --> F[ImGui Editor]
    B --> G[Raylib Viewport]
    E --> C
    D --> C
```

## Executable entry point

`Source/main.cpp` constructs `Engine::Application` and calls `Run()`.

## Main application

`Application` owns:

- `Scene m_scene`
- selected object ID
- current scene path
- code font
- runtime state and UI state stored in `Run()`

## Major subsystems

| Subsystem | Header/source |
|---|---|
| Scene model | `Engine/Scene/Scene.*` |
| Scene JSON | `Engine/Serialization/SceneSerializer.*` |
| Lua runtime | `Engine/Scripting/ScriptRuntime.*` |
| Script workspace | `Engine/EditorUI/LuaScriptWorkspace.*` |
| Text editor | `Engine/EditorUI/LuaCodeEditor.*` |
| Theme/preferences | `Engine/EditorUI/EditorTheme.*`, `EditorPreferences.*` |
| Application/editor | `Engine/Core/Application.*` |
