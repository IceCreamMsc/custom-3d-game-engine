#include "Engine/EditorUI/LuaCodeEditor.h"

#include "raylib.h"
#include "rlImGui.h"

#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>

namespace {

bool ReadFile(const std::filesystem::path& path, std::string& source) {
    std::ifstream input(path, std::ios::binary);
    if (!input) return false;
    source.assign(
        std::istreambuf_iterator<char>(input),
        std::istreambuf_iterator<char>());
    return !input.bad();
}

bool WriteFile(const std::filesystem::path& path, const std::string& source) {
    std::ofstream output(path, std::ios::binary | std::ios::trunc);
    if (!output) return false;
    output.write(source.data(), static_cast<std::streamsize>(source.size()));
    return static_cast<bool>(output);
}

}

int main(int argumentCount, char** arguments) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(1000, 700, "Lua Script Editor");
    SetTargetFPS(60);

    rlImGuiBeginInitImGui();
    ImGui::StyleColorsDark();
    ImGuiIO& io = ImGui::GetIO();
    io.Fonts->Clear();
    io.ConfigWindowsMoveFromTitleBarOnly = true;
    ImFont* codeFont = nullptr;
    if (std::filesystem::exists("Assets/Fonts/JetBrainsMono-Regular.ttf")) {
        codeFont = io.Fonts->AddFontFromFileTTF(
            "Assets/Fonts/JetBrainsMono-Regular.ttf", 15.0f);
    }
    if (codeFont == nullptr) {
        codeFont = io.Fonts->AddFontDefault();
    }
    io.FontDefault = codeFont;
    rlImGuiEndInitImGui();

    Engine::EditorUI::LuaCodeEditor codeEditor;
    std::filesystem::path filePath =
        argumentCount > 1
            ? std::filesystem::weakly_canonical(arguments[1])
            : std::filesystem::current_path() / "Scripts" / "NewScript.lua";

    std::string source;
    const bool loaded = ReadFile(filePath, source);
    if (loaded) {
        codeEditor.Widget().SetText(source);
    } else {
        codeEditor.Widget().SetText(
            "function start()\n"
            "    print(\"Script started\")\n"
            "end\n\n"
            "function update(dt)\n"
            "    -- Runs once per frame while the scene is playing.\n"
            "end\n");
    }
    codeEditor.Widget().SetReadOnly(false);

    std::string status = loaded
        ? "Loaded " + filePath.filename().string()
        : "New script: " + filePath.filename().string();
    bool reloadRequested = false;

    while (!WindowShouldClose()) {
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_S)) {
            if (WriteFile(filePath, codeEditor.Widget().GetText())) {
                status = "Saved " + filePath.filename().string();
            } else {
                status = "Save failed: " + filePath.string();
            }
        }
        if (IsKeyPressed(KEY_F5)) reloadRequested = true;

        BeginDrawing();
        ClearBackground(Color{26, 28, 33, 255});

        rlImGuiBegin();
        ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(viewport->WorkSize);
        ImGui::Begin(
            "Lua Script Editor",
            nullptr,
            ImGuiWindowFlags_NoTitleBar |
            ImGuiWindowFlags_NoCollapse |
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoSavedSettings |
            ImGuiWindowFlags_MenuBar);

        if (ImGui::BeginMenuBar()) {
            if (ImGui::BeginMenu("File")) {
                if (ImGui::MenuItem("Save", "Ctrl+S")) {
                    if (WriteFile(filePath, codeEditor.Widget().GetText())) {
                        status = "Saved " + filePath.filename().string();
                    } else {
                        status = "Save failed: " + filePath.string();
                    }
                }
                if (ImGui::MenuItem("Reload", "F5")) reloadRequested = true;
                ImGui::Separator();
                if (ImGui::MenuItem("Close")) break;
                ImGui::EndMenu();
            }
            ImGui::EndMenuBar();
        }

        if (reloadRequested) {
            std::string diskSource;
            if (ReadFile(filePath, diskSource)) {
                codeEditor.Widget().SetText(diskSource);
                status = "Reloaded " + filePath.filename().string();
            } else {
                status = "Reload failed: " + filePath.string();
            }
            reloadRequested = false;
        }

        ImGui::BeginChild("LuaCodeArea", ImVec2(0.0f, -28.0f), true);
        if (codeFont != nullptr) ImGui::PushFont(codeFont);
        codeEditor.Widget().Render(
            "LuaCodeEditor",
            ImVec2(0.0f, -1.0f),
            false);
        if (codeFont != nullptr) ImGui::PopFont();
        ImGui::EndChild();

        ImGui::TextDisabled("%s", filePath.string().c_str());
        ImGui::SameLine();
        ImGui::TextDisabled("|");
        ImGui::SameLine();
        ImGui::Text("%s", status.c_str());

        ImGui::End();
        rlImGuiEnd();

        EndDrawing();
    }

    rlImGuiShutdown();
    CloseWindow();
    return 0;
}
