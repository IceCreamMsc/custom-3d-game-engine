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
    float accent[3] = {0.545f, 0.471f, 0.965f};
    bool useCustomColors = false;
    float mainBackground[3] = {0.09f, 0.10f, 0.12f};
    float panelBackground[3] = {0.12f, 0.13f, 0.15f};
    float secondaryBackground[3] = {0.16f, 0.17f, 0.19f};
    float text[3] = {0.90f, 0.91f, 0.93f};
    float border[3] = {0.22f, 0.23f, 0.26f};
};

void ApplyTheme(const ThemeSettings& settings);
/// @brief Draws a draggable editor panel splitter and updates the target size.
bool DrawSplitter(const char* id, bool vertical, float* size, float minimum,
    float maximum, float thickness = 5.0f);

}
