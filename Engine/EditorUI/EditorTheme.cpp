#include "Engine/EditorUI/EditorTheme.h"

#include "imgui.h"

#include <algorithm>

namespace Engine::EditorUI {

// ApplyTheme intentionally updates the complete ImGui style table used by the
// editor host, including custom palette overrides.
void ApplyTheme(const ThemeSettings& settings) {
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 0.0f;
    style.ChildRounding = 3.0f;
    style.FrameRounding = 3.0f;
    style.GrabRounding = 3.0f;
    style.PopupRounding = 4.0f;
    style.ScrollbarRounding = 3.0f;
    style.WindowBorderSize = 0.0f;
    style.ChildBorderSize = 1.0f;
    style.FrameBorderSize = 0.0f;
    style.WindowPadding = ImVec2(9.0f, 8.0f);
    style.FramePadding = ImVec2(8.0f, 5.0f);
    style.ItemSpacing = ImVec2(7.0f, 6.0f);
    style.ItemInnerSpacing = ImVec2(6.0f, 4.0f);
    style.ScrollbarSize = 10.0f;
    style.IndentSpacing = 16.0f;
    style.SeparatorTextPadding = ImVec2(8.0f, 4.0f);

    const bool light = settings.mode == ThemeMode::Light;
    const ImVec4 accent(settings.accent[0], settings.accent[1], settings.accent[2], 1.0f);
    const ImVec4 accentMuted(settings.accent[0] * 0.38f, settings.accent[1] * 0.38f,
        settings.accent[2] * 0.38f, 1.0f);
    ImVec4* colors = style.Colors;
    colors[ImGuiCol_Text] = light ? ImVec4(0.12f, 0.13f, 0.15f, 1.0f) : ImVec4(0.95f, 0.96f, 0.98f, 1.0f);
    colors[ImGuiCol_TextDisabled] = light ? ImVec4(0.43f, 0.46f, 0.50f, 1.0f) : ImVec4(0.68f, 0.70f, 0.75f, 1.0f);
    colors[ImGuiCol_WindowBg] = light ? ImVec4(0.88f, 0.89f, 0.91f, 1.0f) : ImVec4(0.09f, 0.02f, 0.16f, 1.0f);
    colors[ImGuiCol_ChildBg] = light ? ImVec4(0.93f, 0.94f, 0.95f, 1.0f) : ImVec4(0.12f, 0.05f, 0.18f, 1.0f);
    colors[ImGuiCol_PopupBg] = light ? ImVec4(0.96f, 0.96f, 0.97f, 0.99f) : ImVec4(0.20f, 0.12f, 0.28f, 0.99f);
    colors[ImGuiCol_Border] = light ? ImVec4(0.75f, 0.77f, 0.80f, 1.0f) : ImVec4(0.30f, 0.32f, 0.38f, 1.0f);
    colors[ImGuiCol_FrameBg] = light ? ImVec4(0.84f, 0.85f, 0.87f, 1.0f) : ImVec4(0.16f, 0.08f, 0.22f, 1.0f);
    colors[ImGuiCol_FrameBgHovered] = light ? ImVec4(0.79f, 0.81f, 0.84f, 1.0f) : ImVec4(0.22f, 0.12f, 0.28f, 1.0f);
    colors[ImGuiCol_FrameBgActive] = light ? ImVec4(0.74f, 0.76f, 0.80f, 1.0f) : ImVec4(0.35f, 0.18f, 0.35f, 1.0f);
    colors[ImGuiCol_TitleBg] = colors[ImGuiCol_WindowBg];
    colors[ImGuiCol_TitleBgActive] = colors[ImGuiCol_WindowBg];
    colors[ImGuiCol_MenuBarBg] = light ? ImVec4(0.83f, 0.84f, 0.86f, 1.0f) : ImVec4(0.09f, 0.02f, 0.16f, 1.0f);
    colors[ImGuiCol_Button] = light ? ImVec4(0.82f, 0.83f, 0.85f, 1.0f) : ImVec4(0.18f, 0.10f, 0.24f, 1.0f);
    colors[ImGuiCol_ButtonHovered] = light ? ImVec4(0.75f, 0.77f, 0.80f, 1.0f) : ImVec4(0.28f, 0.18f, 0.36f, 1.0f);
    colors[ImGuiCol_ButtonActive] = accentMuted;
    colors[ImGuiCol_Header] = light ? ImVec4(0.82f, 0.83f, 0.86f, 1.0f) : ImVec4(0.18f, 0.10f, 0.24f, 1.0f);
    colors[ImGuiCol_HeaderHovered] = light ? ImVec4(0.77f, 0.79f, 0.82f, 1.0f) : ImVec4(0.28f, 0.18f, 0.36f, 1.0f);
    colors[ImGuiCol_HeaderActive] = accentMuted;
    colors[ImGuiCol_CheckMark] = accent;
    colors[ImGuiCol_SliderGrab] = accentMuted;
    colors[ImGuiCol_SliderGrabActive] = accent;
    colors[ImGuiCol_Separator] = colors[ImGuiCol_Border];
    colors[ImGuiCol_SeparatorHovered] = accentMuted;
    colors[ImGuiCol_ResizeGrip] = ImVec4(settings.accent[0], settings.accent[1], settings.accent[2], 0.24f);
    colors[ImGuiCol_ResizeGripHovered] = ImVec4(settings.accent[0], settings.accent[1], settings.accent[2], 0.64f);
    colors[ImGuiCol_ResizeGripActive] = accent;
    colors[ImGuiCol_ScrollbarBg] = colors[ImGuiCol_WindowBg];
    colors[ImGuiCol_ScrollbarGrab] = light ? ImVec4(0.68f, 0.70f, 0.73f, 1.0f) : ImVec4(0.25f, 0.26f, 0.29f, 1.0f);
    colors[ImGuiCol_ScrollbarGrabHovered] = light ? ImVec4(0.58f, 0.60f, 0.64f, 1.0f) : ImVec4(0.33f, 0.34f, 0.38f, 1.0f);
    colors[ImGuiCol_ScrollbarGrabActive] = accentMuted;
    colors[ImGuiCol_NavCursor] = accent;

    if (settings.useCustomColors) {
        const ImVec4 mainBackground(
            settings.mainBackground[0], settings.mainBackground[1], settings.mainBackground[2], 1.0f);
        const ImVec4 panelBackground(
            settings.panelBackground[0], settings.panelBackground[1], settings.panelBackground[2], 1.0f);
        const ImVec4 secondaryBackground(
            settings.secondaryBackground[0], settings.secondaryBackground[1],
            settings.secondaryBackground[2], 1.0f);
        const ImVec4 text(settings.text[0], settings.text[1], settings.text[2], 1.0f);
        const ImVec4 border(settings.border[0], settings.border[1], settings.border[2], 1.0f);
        colors[ImGuiCol_Text] = text;
        colors[ImGuiCol_WindowBg] = mainBackground;
        colors[ImGuiCol_ChildBg] = panelBackground;
        colors[ImGuiCol_PopupBg] = panelBackground;
        colors[ImGuiCol_MenuBarBg] = panelBackground;
        colors[ImGuiCol_FrameBg] = secondaryBackground;
        colors[ImGuiCol_FrameBgHovered] = secondaryBackground;
        colors[ImGuiCol_FrameBgActive] = secondaryBackground;
        colors[ImGuiCol_Button] = secondaryBackground;
        colors[ImGuiCol_ButtonHovered] = panelBackground;
        colors[ImGuiCol_Header] = secondaryBackground;
        colors[ImGuiCol_HeaderHovered] = panelBackground;
        colors[ImGuiCol_Border] = border;
        colors[ImGuiCol_Separator] = border;
        colors[ImGuiCol_ScrollbarBg] = mainBackground;
    }
}

bool DrawSplitter(const char* id, bool vertical, float* size, float minimum,
    float maximum, float thickness, float length) {
    const ImVec2 extent = vertical ? ImVec2(thickness, length) : ImVec2(length, thickness);
    ImGui::PushID(id);
    ImGui::InvisibleButton("##Splitter", extent, ImGuiButtonFlags_MouseButtonLeft);
    const bool hovered = ImGui::IsItemHovered();
    const bool active = ImGui::IsItemActive();
    if (active) {
        const float delta = vertical ? ImGui::GetIO().MouseDelta.x : ImGui::GetIO().MouseDelta.y;
        *size = std::clamp(*size + delta, minimum, maximum);
    }

    ImDrawList* draw = ImGui::GetWindowDrawList();
    const ImVec2 min = ImGui::GetItemRectMin();
    const ImVec2 max = ImGui::GetItemRectMax();
    const ImU32 color = active ? ImGui::GetColorU32(ImGuiCol_ResizeGripActive) :
        hovered ? ImGui::GetColorU32(ImGuiCol_ResizeGripHovered) :
        ImGui::GetColorU32(ImGuiCol_Border);
    if (vertical) {
        const float x = (min.x + max.x) * 0.5f;
        draw->AddLine(ImVec2(x, min.y), ImVec2(x, max.y), color, active || hovered ? 2.0f : 1.0f);
        if (hovered) ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeEW);
    } else {
        const float y = (min.y + max.y) * 0.5f;
        draw->AddLine(ImVec2(min.x, y), ImVec2(max.x, y), color, active || hovered ? 2.0f : 1.0f);
        if (hovered) ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeNS);
    }
    ImGui::PopID();
    return active;
}

}
