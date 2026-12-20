# Project structure

```text
Source/main.cpp                 Main executable entry point
Engine/Core/Application.*       Window, frame loop, editor UI
Engine/Scene/Scene.*            Scene and object model
Engine/Serialization/SceneSerializer.*  JSON scene documents
Engine/Scripting/ScriptRuntime.* Lua execution and bindings
Engine/EditorUI/*.*             Themes, preferences, code editor
Tests/*.cpp                     Standalone CTest executables
Assets/                         Fonts and sample scene
Fonts/                          Custom UI and Lua editor font folders
Builds/                         Generated executable
build/                          CMake/Ninja output
docs/                           VitePress documentation
CMakeLists.txt                  Targets and dependencies
```

## Dependency model

CMake FetchContent provides Raylib, Dear ImGui, rlImGui, nlohmann/json,
ImGuiColorTextEdit, and Lua.
