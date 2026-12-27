#include "Engine/EditorUI/EditorTheme.h"
#include "imgui.h"
#include <cmath>

namespace Engine::EditorUI {

// ------------------------------------------------------------
// Default design tokens implementation
// ------------------------------------------------------------

DesignTokens GetDefaultDarkTokens() {
    return DesignTokens{
        .mainBackground = ImVec4(0.09f, 0.02f, 0.16f, 1.0f),
        .panelBackground = ImVec4(0.12f, 0.05f, 0.18f, 1.0f),
        .secondaryBackground = ImVec4(0.16f, 0.08f, 0.22f, 1.0f),
        .glassBackground = ImVec4(0.20f, 0.12f, 0.28f, 0.55f),
        .electricBlue = ImVec4(0.53f, 0.78f, 0.96f, 1.0f),
        .sapphireBlue = ImVec4(0.45f, 0.65f, 0.85f, 1.0f),
        .emeraldGreen = ImVec4(0.27f, 0.78f, 0.55f, 1.0f),
        .amberWarning = ImVec4(1.0f, 0.85f, 0.2f, 1.0f),
        .crimsonError = ImVec4(1.0f, 0.3f, 0.3f, 1.0f),
        .primaryText = ImVec4(0.95f, 0.96f, 0.98f, 1.0f),
        .secondaryText = ImVec4(0.68f, 0.70f, 0.75f, 1.0f),
        .mutedText = ImVec4(0.55f, 0.57f, 0.62f, 1.0f),
        .border = ImVec4(0.30f, 0.32f, 0.38f, 1.0f),
        .divider = ImVec4(0.35f, 0.37f, 0.43f, 1.0f),
        .focusRing = ImVec4(0.53f, 0.78f, 0.96f, 1.0f),
        .subtleHighlight = ImVec4(0.25f, 0.20f, 0.30f, 0.33f),
        .tableRowDefault = ImVec4(0.18f, 0.12f, 0.20f, 1.0f),
        .tableRowHover = ImVec4(0.25f, 0.18f, 0.28f, 1.0f),
        .buttonBackground = ImVec4(0.14f, 0.06f, 0.14f, 1.0f),
        .buttonHover = ImVec4(0.22f, 0.12f, 0.22f, 1.0f),
        .buttonActive = ImVec4(0.35f, 0.18f, 0.35f, 1.0f),
        .buttonDisabled = ImVec4(0.10f, 0.03f, 0.10f, 1.0f),
        .toggleOn = ImVec4(0.53f, 0.78f, 0.96f, 1.0f),
        .toggleHover = ImVec4(0.45f, 0.68f, 0.88f, 1.0f),
        .checkboxUnchecked = ImVec4(0.55f, 0.57f, 0.62f, 1.0f),
        .checkboxChecked = ImVec4(0.53f, 0.78f, 0.96f, 1.0f),
        .checkboxHover = ImVec4(0.68f, 0.70f, 0.75f, 1.0f),
        .radioUnchecked = ImVec4(0.55f, 0.57f, 0.62f, 1.0f),
        .radioChecked = ImVec4(0.53f, 0.78f, 0.96f, 1.0f),
        .tabInactive = ImVec4(0.20f, 0.12f, 0.24f, 1.0f),
        .tabActive = ImVec4(0.53f, 0.78f, 0.96f, 1.0f),
        .tabHover = ImVec4(0.40f, 0.28f, 0.55f, 1.0f),
        .collapsedText = ImVec4(0.68f, 0.70f, 0.75f, 1.0f),
        .tooltipBackground = ImVec4(0.20f, 0.12f, 0.28f, 0.95f),
        .tooltipText = ImVec4(0.95f, 0.96f, 0.98f, 1.0f),
        .scrollbarBackground = ImVec4(0.20f, 0.12f, 0.28f, 1.0f),
        .scrollbarDrag = ImVec4(0.53f, 0.78f, 0.96f, 0.7f),
        .scrollbarHover = ImVec4(0.68f, 0.80f, 0.98f, 1.0f),
        .comboBackground = ImVec4(0.20f, 0.12f, 0.28f, 1.0f),
        .comboHoveredItem = ImVec4(0.53f, 0.78f, 0.96f, 0.8f),
        .comboActiveItem = ImVec4(0.53f, 0.78f, 0.96f, 1.0f),
        .dragDropTarget = ImVec4(0.53f, 0.78f, 0.96f, 0.45f)
    };
}

DesignTokens GetLightTokens() {
    return DesignTokens{
        .mainBackground = ImVec4(0.95f, 0.95f, 0.97f, 1.0f),
        .panelBackground = ImVec4(0.98f, 0.98f, 1.0f, 1.0f),
        .secondaryBackground = ImVec4(0.90f, 0.90f, 0.94f, 1.0f),
        .glassBackground = ImVec4(0.80f, 0.80f, 0.85f, 0.6f),
        .electricBlue = ImVec4(0.15f, 0.55f, 0.85f, 1.0f),
        .sapphireBlue = ImVec4(0.20f, 0.45f, 0.75f, 1.0f),
        .emeraldGreen = ImVec4(0.25f, 0.65f, 0.45f, 1.0f),
        .amberWarning = ImVec4(1.0f, 0.80f, 0.25f, 1.0f),
        .crimsonError = ImVec4(0.85f, 0.25f, 0.30f, 1.0f),
        .primaryText = ImVec4(0.15f, 0.15f, 0.20f, 1.0f),
        .secondaryText = ImVec4(0.50f, 0.52f, 0.58f, 1.0f),
        .mutedText = ImVec4(0.65f, 0.68f, 0.74f, 1.0f),
        .border = ImVec4(0.70f, 0.72f, 0.78f, 1.0f),
        .divider = ImVec4(0.80f, 0.82f, 0.88f, 1.0f),
        .focusRing = ImVec4(0.15f, 0.55f, 0.85f, 1.0f),
        .subtleHighlight = ImVec4(0.70f, 0.65f, 0.75f, 0.2f),
        .tableRowDefault = ImVec4(1.0f, 1.0f, 1.0f, 1.0f),
        .tableRowHover = ImVec4(0.95f, 0.95f, 0.97f, 1.0f),
        .buttonBackground = ImVec4(0.85f, 0.85f, 0.90f, 1.0f),
        .buttonHover = ImVec4(0.75f, 0.75f, 0.80f, 1.0f),
        .buttonActive = ImVec4(0.65f, 0.65f, 0.70f, 1.0f),
        .buttonDisabled = ImVec4(0.60f, 0.60f, 0.65f, 1.0f),
        .toggleOn = ImVec4(0.15f, 0.55f, 0.85f, 1.0f),
        .toggleHover = ImVec4(0.12f, 0.50f, 0.80f, 1.0f),
        .checkboxUnchecked = ImVec4(0.65f, 0.68f, 0.74f, 1.0f),
        .checkboxChecked = ImVec4(0.15f, 0.55f, 0.85f, 1.0f),
        .checkboxHover = ImVec4(0.75f, 0.78f, 0.84f, 1.0f),
        .radioUnchecked = ImVec4(0.65f, 0.68f, 0.74f, 1.0f),
        .radioChecked = ImVec4(0.15f, 0.55f, 0.85f, 1.0f),
        .tabInactive = ImVec4(0.70f, 0.72f, 0.78f, 1.0f),
        .tabActive = ImVec4(0.15f, 0.55f, 0.85f, 1.0f),
        .tabHover = ImVec4(0.25f, 0.45f, 0.70f, 1.0f),
        .collapsedText = ImVec4(0.50f, 0.52f, 0.58f, 1.0f),
        .tooltipBackground = ImVec4(0.85f, 0.85f, 0.90f, 0.95f),
        .tooltipText = ImVec4(0.15f, 0.15f, 0.20f, 1.0f),
        .scrollbarBackground = ImVec4(0.85f, 0.85f, 0.90f, 1.0f),
        .scrollbarDrag = ImVec4(0.35f, 0.55f, 0.75f, 0.5f),
        .scrollbarHover = ImVec4(0.45f, 0.58f, 0.80f, 1.0f),
        .comboBackground = ImVec4(0.85f, 0.85f, 0.90f, 1.0f),
        .comboHoveredItem = ImVec4(0.35f, 0.55f, 0.75f, 0.8f),
        .comboActiveItem = ImVec4(0.15f, 0.55f, 0.85f, 1.0f),
        .dragDropTarget = ImVec4(0.15f, 0.55f, 0.85f, 0.3f)
    };
}

// ------------------------------------------------------------
// ImGuiStyleColors - color array indexed to ImGuiCol_Normalized
// ------------------------------------------------------------

ImGuiStyleColors::ImGuiStyleColors() {
    // Index 0-3 are reserved/ignored by ImGui, start from idx 1
    // We map our tokens to the most relevant ImGui color indices

    // ImGuiCol_Text
    colors[1] = ImVec4(0.95f, 0.96f, 0.98f, 1.0f);  // primaryText

    // ImGuiCol_TextDisabled
    colors[2] = ImVec4(0.68f, 0.70f, 0.75f, 1.0f);  // secondaryText

    // ImGuiCol_WindowBg
    colors[3] = ImVec4(0.09f, 0.02f, 0.16f, 1.0f);  // mainBackground

    // ImGuiCol_ChildBg
    colors[4] = ImVec4(0.12f, 0.05f, 0.18f, 1.0f);  // panelBackground

    // ImGuiCol_PopupBg
    colors[5] = ImVec4(0.20f, 0.12f, 0.28f, 0.95f);  // tooltipBackground

    // ImGuiCol_Border
    colors[6] = ImVec4(0.30f, 0.32f, 0.38f, 1.0f);  // border

    // ImGuiCol_BorderShadow
    colors[7] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);

    // ImGuiCol_FrameBg
    colors[8] = ImVec4(0.14f, 0.06f, 0.14f, 1.0f);  // buttonBackground

    // ImGuiCol_FrameBgHovered
    colors[9] = ImVec4(0.22f, 0.12f, 0.22f, 1.0f);  // buttonHover

    // ImGuiCol_FrameBgActive
    colors[10] = ImVec4(0.35f, 0.18f, 0.35f, 1.0f);  // buttonActive

    // ImGuiCol_TitleBg
    colors[11] = ImVec4(0.09f, 0.02f, 0.16f, 1.0f);  // mainBackground

    // ImGuiCol_TitleBgActive
    colors[12] = ImVec4(0.09f, 0.02f, 0.16f, 1.0f);  // mainBackground

    // ImGuiCol_TitleBgCollapsed
    colors[13] = ImVec4(0.09f, 0.02f, 0.16f, 1.0f);  // mainBackground

    // ImGuiCol_MenuBarBg
    colors[14] = ImVec4(0.09f, 0.02f, 0.16f, 1.0f);  // mainBackground

    // ImGuiCol_ScrollbarBg
    colors[15] = ImVec4(0.20f, 0.12f, 0.28f, 1.0f);  // scrollbarBackground

    // ImGuiCol_ScrollbarGrab
    colors[16] = ImVec4(0.53f, 0.78f, 0.96f, 0.7f);  // scrollbarDrag

    // ImGuiCol_ScrollbarGrabHovered
    colors[17] = ImVec4(0.68f, 0.80f, 0.98f, 1.0f);  // scrollbarHover

    // ImGuiCol_ScrollbarGrabActive
    colors[18] = ImVec4(0.53f, 0.78f, 0.96f, 1.0f);  // scrollbarDrag active

    // ImGuiCol_ComboBg
    colors[19] = ImVec4(0.20f, 0.12f, 0.28f, 1.0f);  // comboBackground

    // ImGuiCol_CheckMark
    colors[20] = ImVec4(0.53f, 0.78f, 0.96f, 1.0f);  // electric blue checkmark

    // ImGuiCol_SliderGrab
    colors[21] = ImVec4(0.53f, 0.78f, 0.96f, 0.5f);

    // ImGuiCol_SliderGrabActive
    colors[22] = ImVec4(0.53f, 0.78f, 0.96f, 0.8f);

    // ImGuiCol_Button
    colors[23] = ImVec4(0.14f, 0.06f, 0.14f, 1.0f);  // buttonBackground

    // ImGuiCol_ButtonHovered
    colors[24] = ImVec4(0.22f, 0.12f, 0.22f, 1.0f);  // buttonHover

    // ImGuiCol_ButtonActive
    colors[25] = ImVec4(0.35f, 0.18f, 0.35f, 1.0f);  // buttonActive

    // ImGuiCol_Header
    colors[26] = ImVec4(0.12f, 0.05f, 0.18f, 0.0f);  // transparent

    // ImGuiCol_HeaderHovered
    colors[27] = ImVec4(0.22f, 0.12f, 0.22f, 0.5f);

    // ImGuiCol_HeaderActive
    colors[28] = ImVec4(0.35f, 0.18f, 0.35f, 0.6f);

    // ImGuiCol_ColumnHovered
    colors[29] = ImVec4(0.53f, 0.78f, 0.96f, 0.45f);  // drag drop target

    // ImGuiCol_ColumnActive
    colors[30] = ImVec4(0.53f, 0.78f, 0.96f, 0.45f);

    // ImGuiCol_ClosingArrow
    colors[31] = ImVec4(0.68f, 0.70f, 0.75f, 1.0f);  // collapsedText

    // ImGuiCol_ClosingArrowDelete
    colors[32] = ImVec4(0.30f, 0.32f, 0.38f, 1.0f);  // border

    // ImGuiCol_PlotLines
    colors[33] = ImVec4(0.60f, 0.65f, 0.70f, 1.0f);

    // ImGuiCol_PlotLinesHovered
    colors[34] = ImVec4(0.80f, 0.80f, 0.80f, 1.0f);

    // ImGuiCol_PlotHistogram
    colors[35] = ImVec4(0.60f, 0.65f, 0.70f, 1.0f);

    // ImGuiCol_PlotHistogramHovered
    colors[36] = ImVec4(0.80f, 0.80f, 0.80f, 1.0f);

    // ImGuiCol_TableHeaderBg
    colors[37] = ImVec4(0.25f, 0.25f, 0.30f, 1.0f);

    // ImGuiCol_TableBorderStrong
    colors[38] = ImVec4(0.30f, 0.32f, 0.38f, 1.0f);  // border

    // ImGuiCol_TableBorderLight
    colors[39] = ImVec4(0.25f, 0.25f, 0.30f, 0.5f);

    // ImGuiCol_TableRowBg
    colors[40] = ImVec4(0.18f, 0.12f, 0.20f, 1.0f);  // tableRowDefault

    // ImGuiCol_TextSelectedBg
    colors[41] = ImVec4(0.53f, 0.78f, 0.96f, 0.35f);  // electric blue selection
}

// ------------------------------------------------------------
// Apply AAA theme to ImGui
// ------------------------------------------------------------

void ApplyAAATheme(const DesignTokens& tokens) {
    ImGuiStyle& style = ImGui::GetStyle();

    // Apply color palette
    for (int i = 1; i < 41 && i < (int)style.Colors.size(); ++i) {
        if (i < (int)tokens.colors.size()) {
            style.Colors[i] = tokens.colors[i];
        }
    }

    // Apply spacing/sizing from tokens (approximate mapping)
    style.FramePadding = ImVec2(tokens.framePadding, tokens.framePadding);
    style.WindowPadding = ImVec2(tokens.windowPadding, tokens.windowPadding);
    style.ItemSpacing = ImVec2(tokens.itemSpacing, tokens.itemSpacingY);
    style.ItemInnerSpacing = ImVec2(tokens.smallPadding, tokens.smallPadding);
    style.WindowRounding = 4.0f;
    style.FrameRounding = 4.0f;
    style.WindowTitleAlign = ImVec2(0.5f, 0.5f);
    style.ButtonTextAlign = ImVec2(0.5f, 0.5f);
    style.GrabRounding = 4.0f;
    style.GrabMinSize = 12.0f;
    style.ScrollbarRounding = 4.0f;
    style.ScrollbarSize = 14.0f;
    style.WindowMenuButtonPosition = ImGuiDir_Right;

    // Anti-aliasing
    style.AntiAliasedLines = true;
    style.AntiAliasedLinesUseTex = true;
    style.AntiAliasedFill = true;
    style.CurveTessellationTol = 1.25f;
    style.BorderTextStyle = ImGuiTextStyle();

    // Update visuals
    style.WindowTitleAlign = ImVec2(0.5f, 0.5f);
    style.WindowMenuButtonPosition = ImGuiDir_Right;
}

DesignTokens GetDefaultDarkTokens() {
    return DesignTokens{
        .mainBackground = ImVec4(0.09f, 0.02f, 0.16f, 1.0f),
        .panelBackground = ImVec4(0.12f, 0.05f, 0.18f, 1.0f),
        .secondaryBackground = ImVec4(0.16f, 0.08f, 0.22f, 1.0f),
        .glassBackground = ImVec4(0.20f, 0.12f, 0.28f, 0.55f),
        .electricBlue = ImVec4(0.53f, 0.78f, 0.96f, 1.0f),
        .sapphireBlue = ImVec4(0.45f, 0.65f, 0.85f, 1.0f),
        .emeraldGreen = ImVec4(0.27f, 0.78f, 0.55f, 1.0f),
        .amberWarning = ImVec4(1.0f, 0.85f, 0.2f, 1.0f),
        .crimsonError = ImVec4(1.0f, 0.3f, 0.3f, 1.0f),
        .primaryText = ImVec4(0.95f, 0.96f, 0.98f, 1.0f),
        .secondaryText = ImVec4(0.68f, 0.70f, 0.75f, 1.0f),
        .mutedText = ImVec4(0.55f, 0.57f, 0.62f, 1.0f),
        .border = ImVec4(0.30f, 0.32f, 0.38f, 1.0f),
        .divider = ImVec4(0.35f, 0.37f, 0.43f, 1.0f),
        .focusRing = ImVec4(0.53f, 0.78f, 0.96f, 1.0f),
        .subtleHighlight = ImVec4(0.25f, 0.20f, 0.30f, 0.33f),
        .tableRowDefault = ImVec4(0.18f, 0.12f, 0.20f, 1.0f),
        .tableRowHover = ImVec4(0.25f, 0.18f, 0.28f, 1.0f),
        .buttonBackground = ImVec4(0.14f, 0.06f, 0.14f, 1.0f),
        .buttonHover = ImVec4(0.22f, 0.12f, 0.22f, 1.0f),
        .buttonActive = ImVec4(0.35f, 0.18f, 0.35f, 1.0f),
        .buttonDisabled = ImVec4(0.10f, 0.03f, 0.10f, 1.0f),
        .toggleOn = ImVec4(0.53f, 0.78f, 0.96f, 1.0f),
        .toggleHover = ImVec4(0.45f, 0.68f, 0.88f, 1.0f),
        .checkboxUnchecked = ImVec4(0.55f, 0.57f, 0.62f, 1.0f),
        .checkboxChecked = ImVec4(0.53f, 0.78f, 0.96f, 1.0f),
        .checkboxHover = ImVec4(0.68f, 0.70f, 0.75f, 1.0f),
        .radioUnchecked = ImVec4(0.55f, 0.57f, 0.62f, 1.0f),
        .radioChecked = ImVec4(0.53f, 0.78f, 0.96f, 1.0f),
        .tabInactive = ImVec4(0.20f, 0.12f, 0.24f, 1.0f),
        .tabActive = ImVec4(0.53f, 0.78f, 0.96f, 1.0f),
        .tabHover = ImVec4(0.40f, 0.28f, 0.55f, 1.0f),
        .collapsedText = ImVec4(0.68f, 0.70f, 0.75f, 1.0f),
        .tooltipBackground = ImVec4(0.20f, 0.12f, 0.28f, 0.95f),
        .tooltipText = ImVec4(0.95f, 0.96f, 0.98f, 1.0f),
        .scrollbarBackground = ImVec4(0.20f, 0.12f, 0.28f, 1.0f),
        .scrollbarDrag = ImVec4(0.53f, 0.78f, 0.96f, 0.7f),
        .scrollbarHover = ImVec4(0.68f, 0.80f, 0.98f, 1.0f),
        .comboBackground = ImVec4(0.20f, 0.12f, 0.28f, 1.0f),
        .comboHoveredItem = ImVec4(0.53f, 0.78f, 0.96f, 0.8f),
        .comboActiveItem = ImVec4(0.53f, 0.78f, 0.96f, 1.0f),
        .dragDropTarget = ImVec4(0.53f, 0.78f, 0.96f, 0.45f)
    };
}

DesignTokens GetLightTokens() {
    return DesignTokens{
        .mainBackground = ImVec4(0.95f, 0.95f, 0.97f, 1.0f),
        .panelBackground = ImVec4(0.98f, 0.98f, 1.0f, 1.0f),
        .secondaryBackground = ImVec4(0.90f, 0.90f, 0.94f, 1.0f),
        .glassBackground = ImVec4(0.80f, 0.80f, 0.85f, 0.6f),
        .electricBlue = ImVec4(0.15f, 0.55f, 0.85f, 1.0f),
        .sapphireBlue = ImVec4(0.20f, 0.45f, 0.75f, 1.0f),
        .emeraldGreen = ImVec4(0.25f, 0.65f, 0.45f, 1.0f),
        .amberWarning = ImVec4(1.0f, 0.80f, 0.25f, 1.0f),
        .crimsonError = ImVec4(0.85f, 0.25f, 0.30f, 1.0f),
        .primaryText = ImVec4(0.15f, 0.15f, 0.20f, 1.0f),
        .secondaryText = ImVec4(0.50f, 0.52f, 0.58f, 1.0f),
        .mutedText = ImVec4(0.65f, 0.68f, 0.74f, 1.0f),
        .border = ImVec4(0.70f, 0.72f, 0.78f, 1.0f),
        .divider = ImVec4(0.75f, 0.77f, 0.83f, 1.0f),
        .focusRing = ImVec4(0.20f, 0.45f, 0.75f, 1.0f),
        .subtleHighlight = ImVec4(0.85f, 0.85f, 0.90f, 0.2f),
        .tableRowDefault = ImVec4(0.85f, 0.85f, 0.90f, 1.0f),
        .tableRowHover = ImVec4(0.88f, 0.88f, 0.92f, 1.0f),
        .buttonBackground = ImVec4(0.90f, 0.90f, 0.94f, 1.0f),
        .buttonHover = ImVec4(0.85f, 0.85f, 0.89f, 1.0f),
        .buttonActive = ImVec4(0.78f, 0.78f, 0.82f, 1.0f),
        .buttonDisabled = ImVec4(0.65f, 0.65f, 0.70f, 1.0f),
        .toggleOn = ImVec4(0.15f, 0.55f, 0.85f, 1.0f),
        .toggleHover = ImVec4(0.12f, 0.50f, 0.80f, 1.0f),
        .checkboxUnchecked = ImVec4(0.65f, 0.68f, 0.74f, 1.0f),
        .checkboxChecked = ImVec4(0.15f, 0.55f, 0.85f, 1.0f),
        .checkboxHover = ImVec4(0.70f, 0.72f, 0.80f, 1.0f),
        .radioUnchecked = ImVec4(0.65f, 0.68f, 0.74f, 1.0f),
        .radioChecked = ImVec4(0.15f, 0.55f, 0.85f, 1.0f),
        .tabInactive = ImVec4(0.65f, 0.68f, 0.74f, 1.0f),
        .tabActive = ImVec4(0.15f, 0.55f, 0.85f, 1.0f),
        .tabHover = ImVec4(0.20f, 0.45f, 0.75f, 1.0f),
        .collapsedText = ImVec4(0.65f, 0.68f, 0.74f, 1.0f),
        .tooltipBackground = ImVec4(0.15f, 0.15f, 0.20f, 0.95f),
        .tooltipText = ImVec4(0.15f, 0.15f, 0.20f, 1.0f),
        .scrollbarBackground = ImVec4(0.15f, 0.15f, 0.20f, 1.0f),
        .scrollbarDrag = ImVec4(0.15f, 0.55f, 0.85f, 0.7f),
        .scrollbarHover = ImVec4(0.20f, 0.58f, 0.88f, 1.0f),
        .comboBackground = ImVec4(0.65f, 0.68f, 0.74f, 1.0f),
        .comboHoveredItem = ImVec4(0.15f, 0.55f, 0.85f, 0.8f),
        .comboActiveItem = ImVec4(0.15f, 0.55f, 0.85f, 1.0f),
        .dragDropTarget = ImVec4(0.15f, 0.55f, 0.85f, 0.45f)
    };
}

} // namespace Engine::EditorUI