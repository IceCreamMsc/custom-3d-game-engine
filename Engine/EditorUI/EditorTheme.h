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

// Premium design system color constants
constexpr ImVec4 kMainBackground = ImVec4(0.09f, 0.10f, 0.12f, 1.0f);      // Deep graphite
constexpr ImVec4 kSecondaryBackground = ImVec4(0.16f, 0.17f, 0.19f, 1.0f);    // Matte black
constexpr ImVec4 kPrimaryText = ImVec4(0.90f, 0.91f, 0.93f, 1.0f);            // Primary text
constexpr ImVec4 kSecondaryText = ImVec4(0.65f, 0.67f, 0.70f, 1.0f);           // Secondary text
constexpr ImVec4 kBorder = ImVec4(0.22f, 0.23f, 0.26f, 1.0f);                 // Border
constexpr ImVec4 kDivider = ImVec4(0.28f, 0.29f, 0.33f, 1.0f);                // Divider
constexpr ImVec4 kFocusRing = ImVec4(0.53f, 0.78f, 0.96f, 1.0f);              // Electric blue glow
constexpr ImVec4 kElectricBlue = ImVec4(0.53f, 0.78f, 0.96f, 1.0f);            // Electric blue accent
constexpr ImVec4 kSapphireBlue = ImVec4(0.45f, 0.65f, 0.85f, 1.0f);            // Sapphire blue
constexpr ImVec4 kAmberWarning = ImVec4(1.0f, 0.85f, 0.2f, 1.0f);              // Amber warning
constexpr ImVec4 kEmeraldGreen = ImVec4(0.27f, 0.78f, 0.55f, 1.0f);           // Emerald green
constexpr ImVec4 kPanelBackground = ImVec4(0.12f, 0.13f, 0.15f, 1.0f);        // Panel background

/// @brief Draws a draggable editor panel splitter and updates the target size.
bool DrawSplitter(const char* id, bool vertical, float* size, float minimum,
    float maximum, float thickness = 5.0f);

}
