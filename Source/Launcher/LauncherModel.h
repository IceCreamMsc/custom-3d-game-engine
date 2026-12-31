#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace Engine::Launch {

struct SceneEntry {
    std::string name;
    std::filesystem::path relativePath;
    std::filesystem::file_time_type modified;
};

std::filesystem::path FindProjectRoot(const std::filesystem::path& start);
std::vector<SceneEntry> ListScenes(const std::filesystem::path& root);
bool IsValidSceneName(const std::string& name);
bool CreateScene(const std::filesystem::path& root, const std::string& name,
    std::filesystem::path& relativePath, std::string& error);

}
