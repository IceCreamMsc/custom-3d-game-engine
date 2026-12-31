#pragma once

#include "Engine/Core/Application.h"

namespace Engine {

/// @brief Standalone launcher window shown before the main game application.
/// Provides "Start Game" and "Exit" options.
class Launcher {
public:
    /// @brief Runs the launcher window. Returns true if user chose "Start Game".
    static bool Run();

private:
    static void Render();
    static bool m_showStartButton;
    static bool m_showExitButton;
};

} // namespace Engine