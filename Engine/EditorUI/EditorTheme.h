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
    float accent[3] = {0.53f, 0.78f, 0.96f};
    bool useCustomColors = false;
    float mainBackground[3] = {0.09f, 0.02f, 0.16f};
    float panelBackground[3] = {0.12f, 0.05f, 0.18f};
    float secondaryBackground[3] = {0.16f, 0.08f, 0.22f};
    float text[3] = {0.95f, 0.96f, 0.98f};
    float border[3] = {0.30f, 0.32f, 0.38f};
};

void ApplyTheme(const ThemeSettings& settings);
/// @brief Draws a draggable editor panel splitter and updates the target size.
bool DrawSplitter(const char* id, bool vertical, float* size, float minimum,
    float maximum, float thickness = 5.0f, float length = -1.0f);

}
