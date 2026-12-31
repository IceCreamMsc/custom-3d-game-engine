#pragma once

#include <filesystem>
#include <string>

namespace Engine::Launch {

std::filesystem::path ExecutableDirectory();
bool StartEditor(const std::filesystem::path& editor, const std::filesystem::path& workingDirectory,
    const std::filesystem::path& scene, std::string& error);
void ShowFatalError(const std::string& message);

}
