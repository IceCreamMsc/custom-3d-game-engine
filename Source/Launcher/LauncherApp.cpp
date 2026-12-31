#include "Source/Launcher/LauncherApp.h"

#include "Engine/EditorUI/EditorPreferences.h"
#include "Engine/EditorUI/EditorTheme.h"
#include "Source/Launcher/LauncherModel.h"
#include "Source/Launcher/LauncherPlatform.h"

#include "imgui.h"
#include "raylib.h"
#include "rlImGui.h"

#include <chrono>
#include <ctime>
#include <string>
#include <vector>

namespace Engine::Launch {
namespace {

constexpr float SidebarWidth = 220.0f;

std::string FormatTime(std::filesystem::file_time_type time) {
    using namespace std::chrono;
    const auto systemTime = time_point_cast<system_clock::duration>(
        time - std::filesystem::file_time_type::clock::now() + system_clock::now());
    const std::time_t value = system_clock::to_time_t(systemTime);
    char text[32] = {};
    if (const std::tm* local = std::localtime(&value)) {
        std::strftime(text, sizeof(text), "%d %b %Y  %H:%M", local);
    }
    return text;
}

void DrawLogo(float size) {
    const ImVec2 origin = ImGui::GetCursorScreenPos();
    ImDrawList* draw = ImGui::GetWindowDrawList();
    const auto point = [&](float x, float y) {
        return ImVec2(origin.x + x * size, origin.y + y * size);
    };
    draw->AddQuadFilled(point(0.5f, 0.0f), point(1.0f, 0.25f), point(0.5f, 0.5f),
        point(0.0f, 0.25f), IM_COL32(92, 196, 255, 255));
    draw->AddQuadFilled(point(0.0f, 0.25f), point(0.5f, 0.5f), point(0.5f, 1.0f),
        point(0.0f, 0.75f), IM_COL32(0, 162, 255, 255));
    draw->AddQuadFilled(point(0.5f, 0.5f), point(1.0f, 0.25f), point(1.0f, 0.75f),
        point(0.5f, 1.0f), IM_COL32(0, 103, 168, 255));
    ImGui::Dummy(ImVec2(size, size));
}

}

void RunLauncher(const std::filesystem::path& root, const std::filesystem::path& editor) {
    EditorUI::EditorPreferences preferences;
    std::string preferencesError;
    EditorUI::LoadPreferences(preferences, preferencesError);

    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(960, 600, "Custom 3D Game Engine");
    SetWindowMinSize(760, 480);
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    rlImGuiBeginInitImGui();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    constexpr const char* fontPath = "Assets/Fonts/JetBrainsMono-Regular.ttf";
    ImFont* bodyFont = io.Fonts->AddFontFromFileTTF(fontPath, 16.0f);
    ImFont* titleFont = io.Fonts->AddFontFromFileTTF(fontPath, 26.0f);
    if (bodyFont != nullptr) io.FontDefault = bodyFont;
    rlImGuiEndInitImGui();
    EditorUI::ApplyTheme(preferences.theme);

    const auto pushTitleFont = [&]() {
        ImGui::PushFont(titleFont != nullptr ? titleFont : ImGui::GetFont());
    };

    std::vector<SceneEntry> scenes = ListScenes(root);
    char sceneName[64] = {};
    std::string message;
    bool finished = false;

    const auto openEditor = [&](const std::filesystem::path& scene) {
        std::string error;
        if (StartEditor(editor, root, scene, error)) finished = true;
        else message = error;
    };

    const auto createScene = [&]() {
        std::filesystem::path created;
        std::string error;
        if (CreateScene(root, sceneName, created, error)) openEditor(created);
        else message = error;
        scenes = ListScenes(root);
    };

    while (!finished && !WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(Color{46, 46, 46, 255});
        rlImGuiBegin();

        ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));
        ImGui::SetNextWindowSize(ImVec2(static_cast<float>(GetScreenWidth()),
            static_cast<float>(GetScreenHeight())));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
        ImGui::Begin("Launcher", nullptr, ImGuiWindowFlags_NoDecoration |
            ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
        ImGui::PopStyleVar();

        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(20.0f, 20.0f));
        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImGui::GetStyle().Colors[ImGuiCol_MenuBarBg]);
        ImGui::BeginChild("Sidebar", ImVec2(SidebarWidth, 0.0f), ImGuiChildFlags_AlwaysUseWindowPadding);
        ImGui::PopStyleColor();
        DrawLogo(44.0f);
        ImGui::Spacing();
        pushTitleFont();
        ImGui::TextUnformatted("Game Engine");
        ImGui::PopFont();
        ImGui::TextDisabled("Custom 3D");
        ImGui::Dummy(ImVec2(0.0f, 18.0f));
        if (ImGui::Button("Open Editor", ImVec2(-1.0f, 40.0f))) openEditor({});
        if (ImGui::Button("Exit", ImVec2(-1.0f, 34.0f))) finished = true;
        ImGui::SetCursorPosY(ImGui::GetWindowHeight() - 40.0f);
        ImGui::TextDisabled("Version %s", GAME_ENGINE_VERSION);
        ImGui::EndChild();

        ImGui::SameLine(0.0f, 0.0f);
        ImGui::BeginChild("Home", ImVec2(0.0f, 0.0f), ImGuiChildFlags_AlwaysUseWindowPadding);
        pushTitleFont();
        ImGui::TextUnformatted("New scene");
        ImGui::PopFont();
        ImGui::Spacing();
        ImGui::SetNextItemWidth(-130.0f);
        const bool entered = ImGui::InputTextWithHint("##SceneName", "Scene name, e.g. Level 1",
            sceneName, sizeof(sceneName), ImGuiInputTextFlags_EnterReturnsTrue);
        ImGui::SameLine();
        ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyle().Colors[ImGuiCol_ButtonActive]);
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
        const bool clicked = ImGui::Button("Create", ImVec2(-1.0f, 0.0f));
        ImGui::PopStyleColor(2);
        if (entered || clicked) createScene();
        if (!message.empty()) {
            ImGui::TextColored(ImVec4(0.95f, 0.45f, 0.45f, 1.0f), "%s", message.c_str());
        }

        ImGui::Dummy(ImVec2(0.0f, 18.0f));
        pushTitleFont();
        ImGui::TextUnformatted("Recent scenes");
        ImGui::PopFont();
        ImGui::Spacing();
        ImGui::BeginChild("Scenes", ImVec2(0.0f, 0.0f), ImGuiChildFlags_Borders);
        if (scenes.empty()) ImGui::TextDisabled("No scenes yet. Create one above.");
        for (const SceneEntry& scene : scenes) {
            ImGui::PushID(scene.name.c_str());
            if (ImGui::Selectable("##Scene", false, ImGuiSelectableFlags_None,
                    ImVec2(0.0f, 46.0f))) {
                openEditor(scene.relativePath);
            }
            const ImVec2 row = ImGui::GetItemRectMin();
            ImDrawList* draw = ImGui::GetWindowDrawList();
            draw->AddText(ImVec2(row.x + 10.0f, row.y + 5.0f),
                ImGui::GetColorU32(ImGuiCol_Text), scene.name.c_str());
            draw->AddText(ImVec2(row.x + 10.0f, row.y + 25.0f),
                ImGui::GetColorU32(ImGuiCol_TextDisabled), FormatTime(scene.modified).c_str());
            ImGui::PopID();
        }
        ImGui::EndChild();
        ImGui::EndChild();
        ImGui::PopStyleVar();

        ImGui::End();
        rlImGuiEnd();
        EndDrawing();
    }

    rlImGuiShutdown();
    CloseWindow();
}

}
