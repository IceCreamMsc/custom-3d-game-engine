#pragma once

#include <filesystem>

namespace Engine::Launch {

void RunLauncher(const std::filesystem::path& root, const std::filesystem::path& editor);

}
