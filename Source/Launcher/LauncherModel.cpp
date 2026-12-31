#include "Source/Launcher/LauncherModel.h"

#include "Engine/Scene/Scene.h"
#include "Engine/Serialization/SceneSerializer.h"

#include <algorithm>
#include <cctype>
#include <system_error>

namespace Engine::Launch {
namespace {

namespace fs = std::filesystem;

constexpr const char* SceneSuffix = ".scene.json";

fs::path SceneFolder() {
    return fs::path("Assets") / "Scenes";
}

bool IsReservedName(std::string name) {
    for (char& character : name) {
        character = static_cast<char>(std::toupper(static_cast<unsigned char>(character)));
    }
    if (name == "CON" || name == "PRN" || name == "AUX" || name == "NUL") return true;
    return name.size() == 4 && (name.rfind("COM", 0) == 0 || name.rfind("LPT", 0) == 0) &&
        name[3] >= '1' && name[3] <= '9';
}

}

fs::path FindProjectRoot(const fs::path& start) {
    std::error_code error;
    for (fs::path current = start; !current.empty(); current = current.parent_path()) {
        if (fs::exists(current / "Assets" / "Fonts" / "JetBrainsMono-Regular.ttf", error)) {
            return current;
        }
        if (current == current.parent_path()) break;
    }
    return {};
}

std::vector<SceneEntry> ListScenes(const fs::path& root) {
    std::vector<SceneEntry> scenes;
    std::error_code error;
    const std::string suffix = SceneSuffix;
    for (fs::directory_iterator iterator(root / SceneFolder(), error), end;
        !error && iterator != end; iterator.increment(error)) {
        std::error_code entryError;
        if (!iterator->is_regular_file(entryError)) continue;
        const std::string fileName = iterator->path().filename().string();
        if (fileName.size() <= suffix.size() ||
            fileName.compare(fileName.size() - suffix.size(), suffix.size(), suffix) != 0) {
            continue;
        }
        scenes.push_back({fileName.substr(0, fileName.size() - suffix.size()),
            SceneFolder() / fileName, iterator->last_write_time(entryError)});
    }
    std::sort(scenes.begin(), scenes.end(), [](const SceneEntry& left, const SceneEntry& right) {
        return left.modified != right.modified ? left.modified > right.modified
                                               : left.name < right.name;
    });
    return scenes;
}

bool IsValidSceneName(const std::string& name) {
    if (name.empty() || name.size() > 48 || name.front() == ' ' || name.back() == ' ') return false;
    for (const char character : name) {
        const unsigned char value = static_cast<unsigned char>(character);
        if (value > 127 || (!std::isalnum(value) && value != ' ' && value != '-' && value != '_')) {
            return false;
        }
    }
    return !IsReservedName(name);
}

bool CreateScene(const fs::path& root, const std::string& name,
    fs::path& relativePath, std::string& error) {
    if (!IsValidSceneName(name)) {
        error = "Use 1-48 letters, numbers, spaces, - or _.";
        return false;
    }
    const fs::path relative = SceneFolder() / (name + SceneSuffix);
    std::error_code fileError;
    if (fs::exists(root / relative, fileError)) {
        error = "A scene called \"" + name + "\" already exists.";
        return false;
    }
    fs::create_directories(root / SceneFolder(), fileError);
    if (fileError) {
        error = "Could not create the scene folder: " + fileError.message();
        return false;
    }
    Scene scene(name);
    GameObject& cube = scene.CreateObject(ObjectType::Cube, "Cube");
    cube.transform.position.y = 0.5f;
    if (!SceneSerializer::Save(scene, root / relative, error)) return false;
    relativePath = relative;
    return true;
}

}
