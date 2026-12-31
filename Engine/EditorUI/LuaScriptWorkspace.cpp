#include "Engine/EditorUI/LuaScriptWorkspace.h"

#include <fstream>
#include <iterator>
#include <utility>

#include <shellapi.h>

namespace Engine::EditorUI {

// ------------------------------------------------------------
// User Script Directory
// ------------------------------------------------------------

std::filesystem::path LuaScriptWorkspace::GetUserScriptDirectory() {
    // Try to get the per-roaming-app-data folder, fall back to local app data
    // Format: {KnownFolder}\Custom3DGameEngine\Scripts
    PCWSTR appDataPath = nullptr;
    HRESULT hr = SHGetKnownFolderPath(FOLDERID_RoamingAppData, 0, nullptr, &appDataPath);
    if (SUCCEEDED(hr) && appDataPath != nullptr) {
        std::filesystem::path result(appDataPath);
        CoTaskMemFree(appDataPath);
        return result / "Custom3DGameEngine" / "Scripts";
    }
    // Fall back to local app data
    hr = SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &appDataPath);
    if (SUCCEEDED(hr) && appDataPath != nullptr) {
        std::filesystem::path result(appDataPath);
        CoTaskMemFree(appDataPath);
        return result / "Custom3DGameEngine" / "Scripts";
    }
    // Final fallback: user's documents
    return std::filesystem::path("Documents") / "Custom3DGameEngine" / "Scripts";
}

// Dirty state compares the live TextEditor text with the last saved baseline.
bool LuaScriptDocument::IsDirty() const {
    return editor != nullptr && editor->Widget().GetText() != savedText;
}

LuaScriptDocument* LuaScriptWorkspace::OpenFile(
    const std::filesystem::path& path, std::string& error) {
    // Canonicalize before comparing document paths; this prevents duplicate tabs
    // for the same file reached through different relative path spellings.
    error.clear();
    std::error_code canonicalError;
    const std::filesystem::path normalizedPath = std::filesystem::weakly_canonical(path, canonicalError);
    if (canonicalError) {
        error = "Could not resolve script path: " + canonicalError.message();
        return nullptr;
    }

    for (std::size_t index = 0; index < m_documents.size(); ++index) {
        if (m_documents[index]->filePath == normalizedPath) {
            m_activeIndex = index;
            return m_documents[index].get();
        }
    }

    std::ifstream input(normalizedPath, std::ios::binary);
    if (!input) {
        error = "Could not open Lua script: " + normalizedPath.string();
        return nullptr;
    }
    std::string source((std::istreambuf_iterator<char>(input)), std::istreambuf_iterator<char>());
    if (input.bad()) {
        error = "Could not read Lua script: " + normalizedPath.string();
        return nullptr;
    }

    LuaScriptDocument& document = AddDocument(
        normalizedPath.filename().string(), normalizedPath, 0, std::move(source));
    return &document;
}

LuaScriptDocument& LuaScriptWorkspace::OpenSceneScript(
    std::uint64_t objectId, const std::string& name, const std::string& source) {
    // Embedded scripts are keyed by object ID rather than a disk path.
    for (std::size_t index = 0; index < m_documents.size(); ++index) {
        LuaScriptDocument& document = *m_documents[index];
        if (document.objectId == objectId && objectId != 0) {
            m_activeIndex = index;
            return document;
        }
    }
    return AddDocument(name + " (Scene)", {}, objectId, source);
}

LuaScriptDocument* LuaScriptWorkspace::CreateFile(
    const std::filesystem::path& path, const std::string& source, std::string& error) {
    error.clear();
    std::error_code existsError;
    if (std::filesystem::exists(path, existsError)) {
        error = "A file already exists at " + path.string();
        return nullptr;
    }
    if (existsError) {
        error = "Could not check script path: " + existsError.message();
        return nullptr;
    }

    if (!WriteFile(path, source, error)) return nullptr;
    LuaScriptDocument* document = OpenFile(path, error);
    if (document == nullptr) return nullptr;
    return document;
}

bool LuaScriptWorkspace::SaveActive(std::string& error) {
    LuaScriptDocument* document = Active();
    if (document == nullptr) {
        error = "There is no active Lua script.";
        return false;
    }
    return SaveDocument(*document, error);
}

bool LuaScriptWorkspace::SaveActiveAs(const std::filesystem::path& path, std::string& error) {
    LuaScriptDocument* document = Active();
    if (document == nullptr) {
        error = "There is no active Lua script.";
        return false;
    }
    return SaveDocumentAs(*document, path, error);
}

bool LuaScriptWorkspace::Reload(LuaScriptDocument& document, std::string& error) {
    error.clear();
    if (document.filePath.empty()) {
        error = "Embedded scene scripts cannot be reloaded from disk.";
        return false;
    }
    std::ifstream input(document.filePath, std::ios::binary);
    if (!input) {
        error = "Could not reload Lua script: " + document.filePath.string();
        return false;
    }
    std::string source((std::istreambuf_iterator<char>(input)), std::istreambuf_iterator<char>());
    if (input.bad()) {
        error = "Could not read Lua script: " + document.filePath.string();
        return false;
    }
    document.editor->Widget().SetText(source);
    document.savedText = document.editor->Widget().GetText();
    return true;
}

bool LuaScriptWorkspace::SaveDocument(
    LuaScriptDocument& document, std::string& error) {
    if (document.filePath.empty()) {
        // Save to user's script directory by default
        std::filesystem::path userDir = GetUserScriptDirectory();
        std::filesystem::path defaultPath = userDir / (document.title + ".lua");
        // Ensure the directory exists
        std::error_code mkdirError;
        std::filesystem::create_directories(userDir, mkdirError);
        const std::string source = document.editor->Widget().GetText();
        if (!WriteFile(defaultPath, source, error)) return false;
        document.filePath = defaultPath;
        document.title = defaultPath.filename().string();
        document.savedText = source;
        return true;
    }
    const std::string source = document.editor->Widget().GetText();
    if (!WriteFile(document.filePath, source, error)) return false;
    document.savedText = source;
    return true;
}

bool LuaScriptWorkspace::SaveDocumentAs(
    LuaScriptDocument& document, const std::filesystem::path& path, std::string& error) {
    if (path.empty() || path.extension() != ".lua") {
        error = "Lua scripts must be saved with the .lua extension.";
        return false;
    }
    const std::string source = document.editor->Widget().GetText();
    if (!WriteFile(path, source, error)) return false;

    std::error_code canonicalError;
    const std::filesystem::path normalizedPath = std::filesystem::weakly_canonical(path, canonicalError);
    if (canonicalError) {
        error = "Could not resolve saved script path: " + canonicalError.message();
        return false;
    }
    document.filePath = normalizedPath;
    document.title = normalizedPath.filename().string();
    document.savedText = source;
    return true;
}

void LuaScriptWorkspace::MarkSaved(LuaScriptDocument& document) {
    document.savedText = document.editor->Widget().GetText();
}

std::vector<std::unique_ptr<LuaScriptDocument>>& LuaScriptWorkspace::Documents() {
    return m_documents;
}

const std::vector<std::unique_ptr<LuaScriptDocument>>& LuaScriptWorkspace::Documents() const {
    return m_documents;
}

LuaScriptDocument* LuaScriptWorkspace::Active() {
    if (m_documents.empty() || m_activeIndex >= m_documents.size()) return nullptr;
    return m_documents[m_activeIndex].get();
}

const LuaScriptDocument* LuaScriptWorkspace::Active() const {
    if (m_documents.empty() || m_activeIndex >= m_documents.size()) return nullptr;
    return m_documents[m_activeIndex].get();
}

std::size_t LuaScriptWorkspace::ActiveIndex() const {
    return m_activeIndex;
}

void LuaScriptWorkspace::SetActiveIndex(std::size_t index) {
    if (index < m_documents.size()) m_activeIndex = index;
}

void LuaScriptWorkspace::Close(std::size_t index) {
    if (index >= m_documents.size()) return;
    m_documents.erase(m_documents.begin() + static_cast<std::ptrdiff_t>(index));
    if (m_documents.empty()) {
        m_activeIndex = 0;
    } else if (m_activeIndex > index) {
        --m_activeIndex;
    } else if (m_activeIndex >= m_documents.size()) {
        m_activeIndex = m_documents.size() - 1;
    }
}

LuaScriptDocument& LuaScriptWorkspace::AddDocument(
    std::string title, std::filesystem::path path,
    std::uint64_t objectId, std::string source) {
    // AddDocument is the single allocation point for an editor-owned script document.
    auto document = std::make_unique<LuaScriptDocument>();
    document->title = std::move(title);
    document->filePath = std::move(path);
    document->objectId = objectId;
    document->editor = std::make_unique<LuaCodeEditor>();
    document->editor->Widget().SetText(source);
    document->savedText = document->editor->Widget().GetText();
    m_documents.push_back(std::move(document));
    m_activeIndex = m_documents.size() - 1;
    return *m_documents.back();
}

bool LuaScriptWorkspace::WriteFile(
    const std::filesystem::path& path, const std::string& source, std::string& error) {
    error.clear();
    std::error_code directoryError;
    const std::filesystem::path parent = path.parent_path();
    if (!parent.empty()) std::filesystem::create_directories(parent, directoryError);
    if (directoryError) {
        error = "Could not create script folder: " + directoryError.message();
        return false;
    }

    std::ofstream output(path, std::ios::binary | std::ios::trunc);
    if (!output) {
        error = "Could not write Lua script: " + path.string();
        return false;
    }
    output.write(source.data(), static_cast<std::streamsize>(source.size()));
    if (!output) {
        error = "Could not finish writing Lua script: " + path.string();
        return false;
    }
    return true;
}

}
