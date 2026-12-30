#pragma once

namespace Engine::EditorUI {

/// @brief Theme mode selected by the editor.
enum class ThemeMode {
    Dark,
    Light
};

/// @brief UE5-inspired dark charcoal color palette (normalized 0-1 float).
struct UE5DarkPalette {
    /// Main background (window, viewport)
    ImVec4 mainBackground = {0.12f, 0.12f, 0.12f, 1.0f};  // #202020
    /// Panel background (child panels, group boxes)
    ImVec4 panelBackground = {0.14f, 0.14f, 0.14f, 1.0f};  // #242424
    /// Secondary panel (toolbar, raised elements)
    ImVec4 secondaryBackground = {0.15f, 0.15f, 0.15f, 1.0f};  // #262626
    /// Toolbar background
    ImVec4 toolbarBackground = {0.16f, 0.16f, 0.16f, 1.0f};  // #2B2B2B / #303030
    /// Raised elements (cards, groups)
    ImVec4 raisedElements = {0.22f, 0.22f, 0.22f, 1.0f};  // #383838
    /// Hover background
    ImVec4 hoverBackground = {0.26f, 0.26f, 0.26f, 1.0f};  // #414141
    /// Borders / separators
    ImVec4 borders = {0.09f, 0.09f, 0.09f, 1.0f};  // #181818
    /// Primary text
    ImVec4 primaryText = {0.89f, 0.89f, 0.89f, 1.0f};  // #E5E5E5
    /// Secondary text
    ImVec4 secondaryText = {0.64f, 0.64f, 0.64f, 1.0f};  // #A0A0A0
    /// Muted text
    ImVec4 mutedText = {0.47f, 0.47f, 0.47f, 1.0f};  // #777777
    /// Selection blue (main)
    ImVec4 selectionBlue = {0.0f, 0.48f, 0.80f, 1.0f};  // #007ACC
    /// Selection blue (alternative)
    ImVec4 selectionBlueAlt = {0.09f, 0.52f, 0.76f, 1.0f};  // #1685C5
    /// Success color
    ImVec4 success = {0.23f, 0.60f, 0.42f, 1.0f};  // #3B9B68
    /// Warning color
    ImVec4 warning = {0.84f, 0.62f, 0.22f, 1.0f};  // #D69E36
    /// Error color
    ImVec4 error = {0.85f, 0.32f, 0.31f, 1.0f};  // #D9534F
    /// Accent color (used for active elements)
    ImVec4 accent = {0.0f, 0.48f, 0.80f, 1.0f};  // #007ACC
    /// Accent muted
    ImVec4 accentMuted = {0.0f, 0.30f, 0.50f, 1.0f};
};

/// @brief Theme settings combining mode and optional custom overrides.
struct ThemeSettings {
    ThemeMode mode = ThemeMode::Dark;
    bool useCustomColors = false;
    UE5DarkPalette palette;
};

/// @brief Applies the given theme settings to Dear ImGui style.
void ApplyTheme(const ThemeSettings& settings);

/// @brief Draws a draggable editor panel splitter and updates the target size.
bool DrawSplitter(const char* id, bool vertical, float* size, float minimum,
    float maximum, float thickness = 5.0f, float length = -1.0f, float direction = 1.0f);

}
