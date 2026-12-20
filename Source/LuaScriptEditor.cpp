#include "Engine/EditorUI/LuaCodeEditor.h"

#include "raylib.h"
#include "rlImGui.h"

extern "C" {
#include "lua.h"
#include "lauxlib.h"
}

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <regex>
#include <string>
#include <vector>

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

bool IsIdentifierCharacter(char value) {
    const unsigned char character = static_cast<unsigned char>(value);
    return std::isalnum(character) != 0 || value == '_';
}

bool GetCompletionContext(TextEditor& editor,
    std::string& context,
    std::string& typed,
    int& replacementStart) {
    const TextEditor::Coordinates cursor = editor.GetCursorPosition();
    const std::string line = editor.GetCurrentLineText();
    const std::size_t column = std::min(
        static_cast<std::size_t>(std::max(0, cursor.mColumn)),
        line.size());
    std::size_t identifierStart = column;
    while (identifierStart > 0 &&
        IsIdentifierCharacter(line[identifierStart - 1])) {
        --identifierStart;
    }
    typed = line.substr(identifierStart, column - identifierStart);
    replacementStart = static_cast<int>(identifierStart);
    context.clear();
    if (identifierStart > 0 && line[identifierStart - 1] == '.') {
        std::size_t objectStart = identifierStart - 1;
        while (objectStart > 0 &&
            IsIdentifierCharacter(line[objectStart - 1])) {
            --objectStart;
        }
        context = line.substr(objectStart, identifierStart - objectStart);
        replacementStart = static_cast<int>(identifierStart);
    }
    return true;
}

bool ValidateLua(const std::string& source,
    const std::filesystem::path& filePath,
    std::string& diagnostic,
    int& diagnosticLine) {
    lua_State* state = luaL_newstate();
    if (state == nullptr) {
        diagnostic = "Could not create Lua parser state.";
        diagnosticLine = 0;
        return false;
    }
    std::string chunkName = "@" + filePath.string();
    const int result = luaL_loadbuffer(
        state, source.data(), source.size(), chunkName.c_str());
    if (result == LUA_OK) {
        lua_close(state);
        diagnostic = "Syntax is valid.";
        diagnosticLine = 0;
        return true;
    }
    const char* message = lua_tostring(state, -1);
    diagnostic = message == nullptr ? "Unknown Lua syntax error." : message;
    diagnosticLine = 0;
    std::smatch match;
    if (std::regex_search(diagnostic, match, std::regex(":(\\d+):"))) {
        diagnosticLine = std::stoi(match[1].str());
    }
    lua_close(state);
    return false;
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
    bool showCompletions = false;
    bool showApiReference = true;
    std::string diagnostic;
    int diagnosticLine = 0;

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
            if (ImGui::BeginMenu("Edit")) {
                if (ImGui::MenuItem("Undo", "Ctrl+Z",
                        false, codeEditor.Widget().CanUndo())) {
                    codeEditor.Widget().Undo();
                }
                if (ImGui::MenuItem("Redo", "Ctrl+Y",
                        false, codeEditor.Widget().CanRedo())) {
                    codeEditor.Widget().Redo();
                }
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Lua")) {
                if (ImGui::MenuItem("Complete", "Ctrl+Space")) {
                    showCompletions = !showCompletions;
                }
                if (ImGui::MenuItem("Check syntax")) {
                    ValidateLua(
                        codeEditor.Widget().GetText(),
                        filePath,
                        diagnostic,
                        diagnosticLine);
                    TextEditor::ErrorMarkers markers;
                    if (diagnosticLine > 0) {
                        markers[diagnosticLine] = diagnostic;
                    }
                    codeEditor.Widget().SetErrorMarkers(markers);
                }
                ImGui::MenuItem(
                    "Show API reference",
                    nullptr,
                    &showApiReference);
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

        if (ImGui::GetIO().KeyCtrl &&
            ImGui::IsKeyPressed(ImGuiKey_Space)) {
            showCompletions = true;
        }

        const float apiWidth = showApiReference ? 240.0f : 0.0f;
        const float codeWidth = std::max(
            300.0f,
            ImGui::GetContentRegionAvail().x - apiWidth -
            (showApiReference ? 5.0f : 0.0f));

        ImGui::BeginChild("LuaCodeArea", ImVec2(codeWidth, -28.0f), true);
        if (codeFont != nullptr) ImGui::PushFont(codeFont);
        codeEditor.Widget().Render(
            "LuaCodeEditor",
            ImVec2(0.0f, -1.0f),
            false);
        if (codeFont != nullptr) ImGui::PopFont();

        if (showCompletions) {
            std::string context;
            std::string typed;
            int replacementStart = 0;
            GetCompletionContext(
                codeEditor.Widget(),
                context,
                typed,
                replacementStart);
            std::vector<std::string> candidates =
                Engine::EditorUI::LuaCodeEditor::CompletionCandidates(context);

            ImGui::Separator();
            ImGui::TextDisabled("SMART COMPLETION");
            ImGui::BeginChild("LuaCompletionList", ImVec2(0.0f, 130.0f), true);
            int shown = 0;
            for (const std::string& candidate : candidates) {
                if (!typed.empty() &&
                    candidate.rfind(typed, 0) != 0) {
                    continue;
                }
                if (ImGui::Selectable(candidate.c_str())) {
                    const TextEditor::Coordinates cursor =
                        codeEditor.Widget().GetCursorPosition();
                    codeEditor.Widget().SetSelection(
                        TextEditor::Coordinates(
                            cursor.mLine,
                            replacementStart),
                        cursor);
                    codeEditor.Widget().InsertText(candidate);
                    showCompletions = false;
                }
                if (++shown >= 20) break;
            }
            if (shown == 0) {
                ImGui::TextDisabled("No matching suggestions.");
            }
            ImGui::EndChild();
        }

        if (!diagnostic.empty()) {
            ImGui::Separator();
            const bool valid = diagnostic == "Syntax is valid.";
            ImGui::PushStyleColor(
                ImGuiCol_Text,
                valid
                    ? ImVec4(0.35f, 0.78f, 0.53f, 1.0f)
                    : ImVec4(0.90f, 0.36f, 0.40f, 1.0f));
            ImGui::TextWrapped("%s", diagnostic.c_str());
            ImGui::PopStyleColor();
            if (diagnosticLine > 0 &&
                ImGui::SmallButton("Go to error line")) {
                codeEditor.Widget().SetCursorPosition(
                    TextEditor::Coordinates(diagnosticLine - 1, 0));
            }
        }
        ImGui::EndChild();

        if (showApiReference) {
            ImGui::SameLine(0.0f, 5.0f);
            ImGui::BeginChild("LuaApiReference", ImVec2(0.0f, -28.0f), true);
            ImGui::TextUnformatted("LUA API");
            ImGui::TextDisabled("Callbacks: start() and update(dt)");
            ImGui::Separator();
            for (const Engine::EditorUI::LuaApiEntry& api :
                 Engine::EditorUI::LuaCodeEditor::ApiReference()) {
                ImGui::TextColored(
                    ImGui::GetStyle().Colors[ImGuiCol_CheckMark],
                    "%s",
                    api.signature.c_str());
                ImGui::TextWrapped("%s", api.description.c_str());
                ImGui::Spacing();
            }
            ImGui::Separator();
            ImGui::TextDisabled("Input keys");
            ImGui::TextWrapped(
                "W/A/S/D, SPACE, SHIFT, CTRL, arrows, ENTER, ESCAPE");
            ImGui::EndChild();
        }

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
