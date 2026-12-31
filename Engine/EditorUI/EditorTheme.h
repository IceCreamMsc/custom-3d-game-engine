#pragma once

namespace Engine::EditorUI {

/// @brief Theme mode selected by the editor.
enum class ThemeMode {
    Dark,
    Light
};

/// @brief Dear ImGui theme colors and mode.
/// Color arrays contain normalized red, green, and blue components.
struct ThemeSettings {
    ThemeMode mode = ThemeMode::Dark;
    float accent[3] = {0.0f, 0.439f, 0.878f};
    bool useCustomColors = false;
    float mainBackground[3] = {0.082f, 0.082f, 0.082f};
    float panelBackground[3] = {0.141f, 0.141f, 0.141f};
    float secondaryBackground[3] = {0.059f, 0.059f, 0.059f};
    float text[3] = {0.753f, 0.753f, 0.753f};
    float border[3] = {0.059f, 0.059f, 0.059f};
};

void ApplyTheme(const ThemeSettings& settings);
/// @brief Draws a draggable editor panel splitter and updates the target size.
bool DrawSplitter(const char* id, bool vertical, float* size, float minimum,
    float maximum, float thickness = 5.0f, float length = -1.0f, float direction = 1.0f);

}
