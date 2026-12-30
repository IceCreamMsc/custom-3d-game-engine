#include "Engine/EditorUI/EditorTheme.h"

#include "imgui.h"

#include <algorithm>

namespace Engine::EditorUI {

void ApplyTheme(const ThemeSettings& settings) {
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 0.0f;
    style.ChildRounding = 0.0f;
    style.FrameRounding = 3.0f;
    style.GrabRounding = 3.0f;
    style.PopupRounding = 4.0f;
    style.ScrollbarRounding = 3.0f;
    style.WindowBorderSize = 0.0f;
    style.ChildBorderSize = 1.0f;
    style.FrameBorderSize = 0.0f;
    style.WindowPadding = ImVec2(8.0f, 7.0f);
    style.FramePadding = ImVec2(8.0f, 5.0f);
    style.ItemSpacing = ImVec2(6.0f, 5.0f);
    style.ItemInnerSpacing = ImVec2(4.0f, 3.0f);
    style.ScrollbarSize = 10.0f;
    style.IndentSpacing = 14.0f;
    style.SeparatorTextPadding = ImVec2(8.0f, 4.0f);

    const ImVec4* colors = style.Colors;
    colors[ImGuiCol_Text] = settings.primaryText;
    colors[ImGuiCol_TextDisabled] = settings.secondaryText;
    colors[ImGuiCol_WindowBg] = settings.mainBackground;
    colors[ImGuiCol_ChildBg] = settings.panelBackground;
    colors[ImGuiCol_PopupBg] = settings.panelBackground;
    colors[ImGuiCol_Border] = settings.borders;
    colors[ImGuiCol_FrameBg] = settings.secondaryBackground;
    colors[ImGuiCol_FrameBgHovered] = settings.hoverBackground;
    colors[ImGuiCol_FrameBgActive] = settings.raisedElements;
    colors[ImGuiCol_TitleBg] = settings.mainBackground;
    colors[ImGuiCol_TitleBgActive] = settings.mainBackground;
    colors[ImGuiCol_MenuBarBg] = settings.toolbarBackground;
    colors[ImGuiCol_Button] = settings.secondaryBackground;
    colors[ImGuiCol_ButtonHovered] = settings.hoverBackground;
    colors[ImGuiCol_ButtonActive] = settings.selectionBlue;
    colors[ImGuiCol_Header] = settings.secondaryBackground;
    colors[ImGuiCol_HeaderHovered] = settings.hoverBackground;
    colors[ImGuiCol_HeaderActive] = settings.selectionBlue;
    colors[ImGuiCol_CheckMark] = settings.accent;
    colors[ImGuiCol_SliderGrab] = settings.accentMuted;
    colors[ImGuiCol_SliderGrabActive] = settings.accent;
    colors[ImGuiCol_Separator] = settings.borders;
    colors[ImGuiCol_SeparatorHovered] = settings.accent;
    colors[ImGuiCol_ResizeGrip] = ImVec4(settings.accent[0], settings.accent[1], settings.accent[2], 0.24f);
    colors[ImGuiCol_ResizeGripHovered] = ImVec4(settings.accent[0], settings.accent[1], settings.accent[2], 0.64f);
    colors[ImGuiCol_ResizeGripActive] = settings.accent;
    colors[ImGuiCol_ScrollbarBg] = settings.mainBackground;
    colors[ImGuiCol_ScrollbarGrab] = settings.secondaryText;
    colors[ImGuiCol_ScrollbarGrabHovered] = settings.mutedText;
    colors[ImGuiCol_ScrollbarGrabActive] = settings.selectionBlue;
    colors[ImGuiCol_NavCursor] = settings.accent;
}

bool DrawSplitter(const char* id, bool vertical, float* size, float minimum,
    float maximum, float thickness = 5.0f, float length = -1.0f, float direction = 1.0f) {
    const ImVec2 extent = vertical ? ImVec2(thickness, length) : ImVec2(length, thickness);
    ImGui::PushID(id);
    ImGui::InvisibleButton("##Splitter", extent, ImGuiButtonFlags_MouseButtonLeft);
    const bool hovered = ImGui::IsItemHovered();
    const bool active = ImGui::IsItemActive();
    if (active) {
        const float delta = vertical ? ImGui::GetIO().MouseDelta.x : ImGui::GetIO().MouseDelta.y;
        *size = std::clamp(*size + delta * direction, minimum, maximum);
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
