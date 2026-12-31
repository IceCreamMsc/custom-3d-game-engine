#pragma once

#include "Engine/Scene/Scene.h"

#include <cstdint>
#include <memory>
#include <string>

struct ImFont;

namespace Engine {

class ScriptRuntime;

/// @brief Owns the top-level application window and editor frame loop.
///
/// Application creates and runs the Raylib/ImGui editor, owns the active Scene,
/// tracks the selected object, and coordinates scene, serialization, viewport,
/// project-browser, and Lua-script UI state.
class Application {
public:
    /// @brief Initializes Raylib, the ImGui renderer, fonts, and the initial scene.
    Application();

    /// @brief Shuts down ImGui integration and closes the Raylib window.
    ~Application();

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    /// @brief Runs one application-owned frame loop until the window closes.
    ///
    /// The frame loop owns viewport rendering, editor panels, play mode, and
    /// scene/script UI actions. This method does not return until shutdown.
    void Run();

private:
    // Frame state initialization
    Camera3D InitializeFrameState();

    Scene m_scene;
    std::uint64_t m_selectedObjectId = 0;
    std::string m_sceneFilePath;
    ImFont* m_codeFont = nullptr;

    // Play mode state
    bool m_sceneDirty = false;
    bool m_editSceneWasDirty = false;
    bool m_isPlaying = false;
    bool m_isPaused = false;
    Scene m_editSceneBackup;
    std::unique_ptr<ScriptRuntime> m_scriptRuntime;
};

}
