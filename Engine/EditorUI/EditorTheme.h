#pragma once

#include <array>
#include <string_view>

namespace Engine::EditorUI {

/// @brief Premium design system color tokens for AAA game engine editor.
/// All colors use normalized RGB (0.0–1.0) with alpha where applicable.
struct DesignTokens {
    /// Window/panel background - deep graphite matte black
    ImVec4 mainBackground{0.09f, 0.02f, 0.16f, 1.0f};

    /// Panel surfaces - slightly lighter charcoal
    ImVec4 panelBackground{0.12f, 0.05f, 0.18f, 1.0f};

    /// Secondary panels/cards - matte black with subtle tint
    ImVec4 secondaryBackground{0.16f, 0.08f, 0.22f, 1.0f};

    /// Translucent glass/overlay effects
    ImVec4 glassBackground{0.20f, 0.12f, 0.28f, 0.55f};

    /// Primary accent - electric blue
    ImVec4 electricBlue{0.53f, 0.78f, 0.96f, 1.0f};

    /// Secondary accent - sapphire blue
    ImVec4 sapphireBlue{0.45f, 0.65f, 0.85f, 1.0f};

    /// Success/positive feedback - emerald green
    ImVec4 emeraldGreen{0.27f, 0.78f, 0.55f, 1.0f};

    /// Warning/attention - amber
    ImVec4 amberWarning{1.0f, 0.85f, 0.2f, 1.0f};

    /// Error/critical - crimson
    ImVec4 crimsonError{1.0f, 0.3f, 0.3f, 1.0f};

    /// Primary text - high legibility on dark
    ImVec4 primaryText{0.95f, 0.96f, 0.98f, 1.0f};

    /// Secondary text - muted/disabled
    ImVec4 secondaryText{0.68f, 0.70f, 0.75f, 1.0f};

    /// Muted text - placeholders, hints
    ImVec4 mutedText{0.55f, 0.57f, 0.62f, 1.0f};

    /// Borders and separators
    ImVec4 border{0.30f, 0.32f, 0.38f, 1.0f};

    /// Divider lines
    ImVec4 divider{0.35f, 0.37f, 0.43f, 1.0f};

    /// Focus ring for active elements
    ImVec4 focusRing{0.53f, 0.78f, 0.96f, 1.0f};

    /// subtle background highlight
    ImVec4 subtleHighlight{0.25f, 0.20f, 0.30f, 0.33f};

    /// Table row alternating colors
    ImVec4 tableRowDefault{0.18f, 0.12f, 0.20f, 1.0f};
    ImVec4 tableRowHover{0.25f, 0.18f, 0.28f, 1.0f};

    /// Button colors
    ImVec4 buttonBackground{0.14f, 0.06f, 0.14f, 1.0f};
    ImVec4 buttonHover{0.22f, 0.12f, 0.22f, 1.0f};
    ImVec4 buttonActive{0.35f, 0.18f, 0.35f, 1.0f};
    ImVec4 buttonDisabled{0.10f, 0.03f, 0.10f, 1.0f};

    /// Toggle/button on state
    ImVec4 toggleOn{0.53f, 0.78f, 0.96f, 1.0f};
    ImVec4 toggleHover{0.45f, 0.68f, 0.88f, 1.0f};

    /// Checkbox colors
    ImVec4 checkboxUnchecked{0.55f, 0.57f, 0.62f, 1.0f};
    ImVec4 checkboxChecked{0.53f, 0.78f, 0.96f, 1.0f};
    ImVec4 checkboxHover{0.68f, 0.70f, 0.75f, 1.0f};

    /// Radio button
    ImVec4 radioUnchecked{0.55f, 0.57f, 0.62f, 1.0f};
    ImVec4 radioChecked{0.53f, 0.78f, 0.96f, 1.0f};

    /// Tab colors
    ImVec4 tabInactive{0.20f, 0.12f, 0.24f, 1.0f};
    ImVec4 tabActive{0.53f, 0.78f, 0.96f, 1.0f};
    ImVec4 tabHover{0.40f, 0.28f, 0.55f, 1.0f};

    /// Collapsed triangle/marker color
    ImVec4 collapsedText{0.68f, 0.70f, 0.75f, 1.0f};

    /// Tooltip background
    ImVec4 tooltipBackground{0.20f, 0.12f, 0.28f, 0.95f};
    ImVec4 tooltipText{0.95f, 0.96f, 0.98f, 1.0f};

    /// Scrollbar colors
    ImVec4 scrollbarBackground{0.20f, 0.12f, 0.28f, 1.0f};
    ImVec4 scrollbarDrag{0.53f, 0.78f, 0.96f, 0.7f};
    ImVec4 scrollbarHover{0.68f, 0.80f, 0.98f, 1.0f};

    /// Combo box colors
    ImVec4 comboBackground{0.20f, 0.12f, 0.28f, 1.0f};
    ImVec4 comboHoveredItem{0.53f, 0.78f, 0.96f, 0.8f};
    ImVec4 comboActiveItem{0.53f, 0.78f, 0.96f, 1.0f};

    /// Drag and drop visuals
    ImVec4 dragDropTarget{0.53f, 0.78f, 0.96f, 0.45f};
};

/// @brief Spacing and sizing tokens based on 8px grid system.
struct SpacingTokens {
    /// Standard padding inside frames/panels
    float framePadding = 8.0f;

    /// Standard item spacing (horizontal between items)
    float itemSpacing = 6.0f;

    /// Standard vertical spacing between items
    float itemSpacingY = 8.0f;

    /// Window padding
    float windowPadding = 12.0f;

    /// Small padding for compact controls
    float smallPadding = 4.0f;

    /// Medium padding for sections
    float mediumPadding = 10.0f;

    /// Large padding for major sections
    float largePadding = 16.0f;

    /// Extra large padding for groups
    float xlargePadding = 20.0f;

    /// Standard button height
    float buttonHeight = 32.0f;

    /// Compact button height
    float compactButtonHeight = 28.0f;

    /// Mini button height
    float miniButtonHeight = 24.0f;

    /// Standard icon size
    float iconSize = 16.0f;

    /// Small icon size
    float smallIconSize = 14.0f;

    /// Large icon size
    float largeIconSize = 24.0f;

    /// Handle size for transform gizmo
    float gizmoHandleSize = 10.0f;

    /// Mini gizmo handle size
    float miniGizmoHandleSize = 6.0f;

    /// Avatar/icon padding
    float avatarPadding = 6.0f;

    /// Minimum panel width
    float minPanelWidth = 200.0f;

    /// Maximum panel width
    float maxPanelWidth = 400.0f;

    /// Viewport minimum width
    float minViewportWidth = 600.0f;

    /// Viewport maximum width (cap as percentage of total)
    float maxViewportWidthPercent = 0.65f;

    /// Collapsed panel width
    float collapsedWidth = 24.0f;

    /// Splitter thickness
    float splitterThickness = 4.0f;

    /// Splitter hover thickness
    float splitterHoverThickness = 6.0f;

    /// Group box/text padding
    float groupPadding = 6.0f;

    /// Section indent level
    float indentLevel = 12.0f;

    /// Section header indentation
    float sectionIndent = 8.0f;
};

/// @brief Applied ImGui style colors array (41 entries).
/// Must be indexed to match ImGuiCol_Normalized enum values.
struct ImGuiStyleColors {
    std::array<ImVec4, 41> colors;

    ImGuiStyleColors();
};

/// @brief Load the design token-based ImGui theme.
/// Replaces the default ImGui dark theme with the AAA editor theme.
void ApplyAAATheme(const DesignTokens& tokens = DesignTokens());

/// @brief Get the default design tokens for the dark AAA theme.
DesignTokens GetDefaultDarkTokens();

/// @brief Get the default design tokens for the light AAA theme.
DesignTokens GetLightTokens();

} // namespace Engine::EditorUI