#pragma once

#include "Engine/EditorUI/LuaCodeEditor.h"

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

namespace Engine::EditorUI {

struct LuaScriptDocument {
    std::string title;
    std::filesystem::path filePath;
    std::uint64_t objectId = 0;
    std::string savedText;
    std::unique_ptr<LuaCodeEditor> editor;

    bool IsDirty() const;
};

class LuaScriptWorkspace {
public:
    LuaScriptDocument* OpenFile(const std::filesystem::path& path, std::string& error);
    LuaScriptDocument& OpenSceneScript(std::uint64_t objectId, const std::string& name,
        const std::string& source);
    LuaScriptDocument* CreateFile(const std::filesystem::path& path,
        const std::string& source, std::string& error);

    bool SaveActive(std::string& error);
    bool SaveActiveAs(const std::filesystem::path& path, std::string& error);
    bool Reload(LuaScriptDocument& document, std::string& error);
    bool SaveDocument(LuaScriptDocument& document, std::string& error);
    bool SaveDocumentAs(LuaScriptDocument& document,
        const std::filesystem::path& path, std::string& error);
    void MarkSaved(LuaScriptDocument& document);

    std::vector<std::unique_ptr<LuaScriptDocument>>& Documents();
    const std::vector<std::unique_ptr<LuaScriptDocument>>& Documents() const;
    LuaScriptDocument* Active();
    const LuaScriptDocument* Active() const;
    std::size_t ActiveIndex() const;
    void SetActiveIndex(std::size_t index);
    void Close(std::size_t index);

private:
    LuaScriptDocument& AddDocument(std::string title, std::filesystem::path path,
        std::uint64_t objectId, std::string source);
    static bool WriteFile(const std::filesystem::path& path,
        const std::string& source, std::string& error);

    std::vector<std::unique_ptr<LuaScriptDocument>> m_documents;
    std::size_t m_activeIndex = 0;
};

}
