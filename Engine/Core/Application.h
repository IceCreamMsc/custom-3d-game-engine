#pragma once

#include "Engine/Scene/Scene.h"

#include <cstdint>
#include <string>

struct ImFont;

namespace Engine {

class Application {
public:
    Application();
    ~Application();

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    void Run();

private:
    void DrawFrame();

    Scene m_scene;
    std::uint64_t m_selectedObjectId = 0;
    std::string m_sceneFilePath;
    ImFont* m_codeFont = nullptr;
};

}
