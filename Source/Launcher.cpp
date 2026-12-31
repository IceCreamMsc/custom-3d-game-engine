#include "Launcher.h"

#include "Engine/Core/Application.h"

#include "raylib.h"
#include "rlImGui.h"

#include <cmath>

namespace Engine {

bool Launcher::m_showStartButton = true;
bool Launcher::m_showExitButton = true;

bool Launcher::Run() {
    // Initialize Rayla window for the launcher
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(800, 450, "Custom 3D Game Engine - Launcher");

    // Initialize ImGui for Raylib
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    ImGui::StyleColorsDark();
    rlImGuiSetup();

    bool started = false;

    while (!WindowShouldClose()) {
        rlImGuiBegin();

        ImGui::SetNextWindowSize(ImVec2(400, 250), ImGuiCond_FirstUseEver);
        ImGui::Begin("Launcher", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);

        ImGui::SetWindowFontScale(2.0f);
        ImGui::Text("Custom 3D Game Engine");
        ImGui::SetWindowFontScale(1.0f);
        ImGui::Separator();

        if (ImGui::Button("Start Game", ImVec2(200, 50))) {
            started = true;
            break;
        }

        ImGui::SameLine();
        if (ImGui::Button("Exit", ImVec2(200, 50))) {
            break;
        }

        ImGui::End();
        rlImGuiEnd();

        // Draw here since we're using rlImGui
        BeginDrawing();
        ClearBackground(BLACK);
        rlImGuiDraw();
        EndDrawing();
    }

    // Cleanup ImGui
    rlImGuiShutdown();
    ImGui::DestroyContext();
    CloseWindow();

    return started;
}

} // namespace Engine