#include "Engine/EditorUI/LuaScriptWorkspace.h"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

namespace {

bool Check(bool condition, const char* message) {
    if (!condition) std::cerr << message << '\n';
    return condition;
}

std::string WithoutTrailingNewlines(std::string text) {
    while (!text.empty() && text.back() == '\n') text.pop_back();
    return text;
}

struct TempDirectoryCleanup {
    std::filesystem::path path;

    ~TempDirectoryCleanup() {
        std::error_code error;
        std::filesystem::remove_all(path, error);
    }
};

}

int main() {
    const std::filesystem::path testDirectory =
        std::filesystem::temp_directory_path() /
        ("custom-3d-game-engine-lua-workspace-" +
            std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    const TempDirectoryCleanup cleanup{testDirectory};
    const std::filesystem::path firstPath = testDirectory / "Scripts" / "First.lua";
    const std::filesystem::path secondPath = testDirectory / "Scripts" / "Second.lua";
    std::string error;

    Engine::EditorUI::LuaScriptWorkspace workspace;
    auto* first = workspace.CreateFile(firstPath, "function start() end\n", error);
    if (!Check(first != nullptr, error.c_str())) return 1;
    if (!Check(!first->IsDirty(), "New script unexpectedly starts dirty.")) return 1;
    first->editor->Widget().SetText("function start()\n    print(\"saved\")\nend\n");
    if (!Check(first->IsDirty(), "Editor changes were not detected.")) return 1;
    if (!Check(workspace.SaveActive(error), error.c_str())) return 1;
    if (!Check(!first->IsDirty(), "Saving did not clear the script's dirty state.")) return 1;

    auto* second = workspace.CreateFile(secondPath, "function update(dt) end\n", error);
    if (!Check(second != nullptr, error.c_str())) return 1;
    if (!Check(workspace.Documents().size() == 2 && workspace.Active() == second,
            "Opening a second script did not create an independent active tab.")) return 1;
    if (!Check(workspace.OpenFile(firstPath, error) == first &&
            workspace.Documents().size() == 2,
            "Opening an already-open script created a duplicate tab.")) return 1;

    {
        std::ofstream externalEdit(firstPath, std::ios::trunc);
        externalEdit << "function reload() end\n";
    }
    if (!Check(workspace.Reload(*first, error), error.c_str())) return 1;
    if (!Check(WithoutTrailingNewlines(first->editor->Widget().GetText()) ==
            "function reload() end" && !first->IsDirty(),
            "Reload did not replace the script source from disk.")) return 1;

    first->editor->Widget().SetText("function renamed() end\n");
    const std::filesystem::path renamedPath = testDirectory / "Scripts" / "Renamed.lua";
    if (!Check(workspace.SaveDocumentAs(*first, renamedPath, error), error.c_str())) return 1;
    if (!Check(first->filePath == std::filesystem::weakly_canonical(renamedPath) &&
            !first->IsDirty(),
            "Save As did not update the file path or dirty state.")) return 1;

    const auto suggestions = Engine::EditorUI::LuaCodeEditor::CompletionCandidates("game.");
    if (!Check(std::find(suggestions.begin(), suggestions.end(), "translate") != suggestions.end() &&
            std::find(suggestions.begin(), suggestions.end(), "set_position") != suggestions.end(),
            "Completion list does not contain registered game APIs.")) return 1;
    if (!Check(Engine::EditorUI::LuaCodeEditor::CompletionCandidates("physics.").empty(),
            "Completion list advertises an engine API that is not registered.")) return 1;

    return 0;
}
