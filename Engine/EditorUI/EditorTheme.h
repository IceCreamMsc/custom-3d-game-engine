#pragma once

namespace Engine::EditorUI {

/// @brief Theme mode selected by the editor.
enum class ThemeMode {
    Dark,
    Light
};

/// @brief Theme settings combining mode and optional custom overrides.
/// This is the single source of truth for editor theme colors.
/// All code should use ThemeSettings and ApplyTheme() instead of maintaining
/// separate color definitions.
struct ThemeSettings {
    ThemeMode mode = ThemeMode::Dark;
    bool useCustomColors = false;
    /// Primary text color (high legibility)
    ImVec4 primaryText = {0.95f, 0.96f, 0.98f, 1.0f};
    /// Secondary text color (muted, disabled)
    ImVec4 secondaryText = {0.68f, 0.70f, 0.75f, 1.0f};
    /// Muted text color (placeholders, hints)
    ImVec4 mutedText = {0.55f, 0.57f, 0.62f, 1.0f};
    /// Main background (window, viewport)
    ImVec4 mainBackground = {0.09f, 0.02f, 0.16f, 1.0f};
    /// Panel background (child panels, group boxes)
    ImVec4 panelBackground = {0.12f, 0.05f, 0.18f, 1.0f};
    /// Secondary panel (toolbar, cards, frames)
    ImVec4 secondaryBackground = {0.16f, 0.08f, 0.22f, 1.0f};
    /// Toolbar background
    ImVec4 toolbarBackground = {0.20f, 0.12f, 0.28f, 0.55f};
    /// Raised elements (cards, groups)
    ImVec4 raisedElements = {0.22f, 0.22f, 0.22f, 1.0f};
    /// Hover background
    ImVec4 hoverBackground = {0.53f, 0.78f, 0.96f, 1.0f};
    /// Borders / separators
    ImVec4 borders = {0.30f, 0.32f, 0.38f, 1.0f};
    /// Divider line
    ImVec4 divider = {0.35f, 0.37f, 0.43f, 1.0f};
    /// Focus ring
    ImVec4 focusRing = {0.53f, 0.78f, 0.96f, 1.0f};
};

/// @brief Applies the given theme settings to Dear ImGui style.
/// This is the single place that maps ThemeSettings to ImGui Col indices.
void ApplyTheme(const ThemeSettings& settings);

/// @brief Draws a draggable editor panel splitter and updates the target size.
bool DrawSplitter(const char* id, bool vertical, float* size, float minimum,
    float maximum, float thickness = 5.0f, float length = -1.0f, float direction = 1.0f);

}
