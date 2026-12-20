#pragma once

#include <cstdint>

#include "TextEditor.h"

#include <string>
#include <vector>

namespace Engine::EditorUI {

/// @brief One API entry used by completion and API-reference UI.
struct LuaApiEntry {
    std::string label;
    std::string signature;
    std::string description;
};

/// @brief Wraps the ImGuiColorTextEdit TextEditor with Lua language settings.
class LuaCodeEditor {
public:
    /// @brief Creates a Lua syntax editor with engine API and completion metadata.
    LuaCodeEditor();

    TextEditor& Widget();
    const TextEditor& Widget() const;

    static const std::vector<LuaApiEntry>& ApiReference();
    static std::vector<std::string> CompletionCandidates(const std::string& context);

private:
    TextEditor m_editor;
};

}
