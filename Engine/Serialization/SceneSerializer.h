#pragma once

#include "Engine/Scene/Scene.h"

#include <filesystem>
#include <string>

namespace Engine {

class SceneSerializer {
public:
    static bool Save(const Scene& scene, const std::filesystem::path& path, std::string& error);
    static bool Load(const std::filesystem::path& path, Scene& scene, std::string& error);
};

}
