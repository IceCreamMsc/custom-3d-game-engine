#pragma once

#include "Engine/Scene/Scene.h"

#include <filesystem>
#include <string>

namespace Engine {

/// @brief JSON scene file reader and writer.
///
/// This class has no persistent state. Save and Load return descriptive errors
/// through an output string and do not expose partial scene state on load failure.
class SceneSerializer {
public:
    static bool Save(const Scene& scene, const std::filesystem::path& path, std::string& error);
    static bool Load(const std::filesystem::path& path, Scene& scene, std::string& error);
};

}
