#pragma once

#include <cstdint>

#include "TextEditor.h"

#include <string>
#include <vector>

namespace Engine::EditorUI {

struct LuaApiEntry {
    std::string label;
    std::string signature;
    std::string description;
};

class LuaCodeEditor {
public:
    LuaCodeEditor();

    TextEditor& Widget();
    const TextEditor& Widget() const;

    static const std::vector<LuaApiEntry>& ApiReference();
    static std::vector<std::string> CompletionCandidates(const std::string& context);

private:
    TextEditor m_editor;
};

}
