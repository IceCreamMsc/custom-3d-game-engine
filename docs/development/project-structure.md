# Project Structure

```text
Source/main.cpp                 executable entry point
Source/LuaScriptEditor.cpp      standalone Lua code editor executable
Engine/Core/Application.*       window, frame loop, all editor UI
Engine/Scene/Scene.*            scene object model
Engine/Serialization/SceneSerializer.*  JSON scenes
Engine/Scripting/ScriptRuntime.* Lua states and bindings
Engine/EditorUI/*.h/.cpp        preferences, theme, Lua editor
Tests/*.cpp                     standalone test executables
Assets/                         fonts and default scene
Builds/                         generated executable
build/                          CMake/Ninja build output
docs/                           this documentation
CMakeLists.txt                  targets and dependencies
```

## Header/source relationship

Most public types are declared in headers and implemented in matching source
files. `Application::Run` contains most editor behavior rather than separate UI classes.
