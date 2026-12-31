#pragma once

#include "Engine/EditorUI/LuaCodeEditor.h"

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

#include <shellapi.h>  // for SHGetKnownFolderPath

namespace Engine::EditorUI {

/// @brief One open Lua editor document.
///
/// filePath is empty for an embedded scene script. For file-backed documents,
/// filePath identifies the owned editor document's source file.
struct LuaScriptDocument {
    std::string title;
    std::filesystem::path filePath;
    std::uint64_t objectId = 0;
    std::string savedText;
    std::unique_ptr<LuaCodeEditor> editor;

    bool IsDirty() const;
};

/// @brief Owns open Lua script documents and tracks the active tab.
///
/// Documents are allocated in this class and borrowed by the editor UI.
/// Closing a document destroys its LuaCodeEditor; callers must not retain pointers
/// to it after Close().
class LuaScriptWorkspace {
public:
    /// @brief Returns the user's script directory path (e.g. %APPDATA%/Custom3DGameEngine/Scripts).
    /// Scripts are saved here by default instead of the project's Scripts/ folder.
    static std::filesystem::path GetUserScriptDirectory();

    /// @brief Opens a file-backed Lua document or activates an existing tab.
    LuaScriptDocument* OpenFile(const std::filesystem::path& path, std::string& error);

    /// @brief Opens or activates an embedded Lua document associated with an object.
    LuaScriptDocument& OpenSceneScript(std::uint64_t objectId, const std::string& name,
        const std::string& source);

    /// @brief Creates a .lua file, then opens it as an active document.
    LuaScriptDocument* CreateFile(const std::filesystem::path& path,
        const std::string& source, std::string& error);

    /// @brief Saves the active file-backed document.
    bool SaveActive(std::string& error);

    /// @brief Saves the active document to a caller-supplied path.
    bool SaveActiveAs(const std::filesystem::path& path, std::string& error);

    /// @brief Replaces editor text from disk for a file-backed document.
    bool Reload(LuaScriptDocument& document, std::string& error);

    /// @brief Saves a document to its current file path.
    bool SaveDocument(LuaScriptDocument& document, std::string& error);

    /// @brief Saves a document to a new path and updates its file metadata.
    bool SaveDocumentAs(LuaScriptDocument& document,
        const std::filesystem::path& path, std::string& error);

    /// @brief Records the current editor text as the saved baseline.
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
