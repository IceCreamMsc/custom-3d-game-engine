#include "Engine/Core/Application.h"

#include "raylib.h"
#include "rlImGui.h"
#include "imgui.h"

#include <string>

namespace Engine {

Application::Application() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(1280, 720, "GameEngine Editor");
    SetTargetFPS(60);
    rlImGuiSetup(true);
}

Application::~Application() {
    rlImGuiShutdown();
    CloseWindow();
}

void Application::Run() {
    Camera3D camera{};
    camera.position = {8.0f, 6.0f, 8.0f};
    camera.target = {0.0f, 0.0f, 0.0f};
    camera.up = {0.0f, 1.0f, 0.0f};
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    RenderTexture2D viewportTexture = LoadRenderTexture(1280, 720);
    bool wireframe = false;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(Color{24, 26, 31, 255});

        rlImGuiBegin();

        ImGuiViewport* mainViewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(mainViewport->WorkPos);
        ImGui::SetNextWindowSize(mainViewport->WorkSize);
        ImGuiWindowFlags hostFlags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse |
            ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBringToFrontOnFocus |
            ImGuiWindowFlags_MenuBar;
        ImGui::Begin("GameEngine", nullptr, hostFlags);

        if (ImGui::BeginMenuBar()) {
            if (ImGui::BeginMenu("File")) {
                ImGui::MenuItem("New Scene");
                ImGui::MenuItem("Open Scene");
                ImGui::MenuItem("Save Scene");
                ImGui::MenuItem("Save Scene As...");
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Edit")) { ImGui::MenuItem("Undo"); ImGui::MenuItem("Redo"); ImGui::EndMenu(); }
            if (ImGui::BeginMenu("View")) { ImGui::MenuItem("Wireframe", nullptr, &wireframe); ImGui::EndMenu(); }
            if (ImGui::BeginMenu("Create")) { ImGui::MenuItem("Empty Object"); ImGui::MenuItem("Cube"); ImGui::MenuItem("Camera"); ImGui::MenuItem("Light"); ImGui::EndMenu(); }
            if (ImGui::BeginMenu("Window")) { ImGui::MenuItem("World Outliner"); ImGui::MenuItem("Details"); ImGui::MenuItem("Content Browser"); ImGui::EndMenu(); }
            if (ImGui::BeginMenu("Help")) { ImGui::MenuItem("Documentation"); ImGui::EndMenu(); }
            ImGui::EndMenuBar();
        }

        ImGui::BeginChild("Toolbar", ImVec2(0, 34), true);
        ImGui::Button("Save", ImVec2(70, 0)); ImGui::SameLine();
        ImGui::Button("Undo", ImVec2(70, 0)); ImGui::SameLine();
        ImGui::Button("Redo", ImVec2(70, 0)); ImGui::SameLine();
        ImGui::SetCursorPosX(ImGui::GetWindowWidth() * 0.42f);
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.55f, 0.25f, 1.0f));
        ImGui::Button("Play", ImVec2(70, 0)); ImGui::PopStyleColor(); ImGui::SameLine();
        ImGui::Button("Pause", ImVec2(70, 0)); ImGui::SameLine();
        ImGui::Button("Stop", ImVec2(70, 0));
        ImGui::EndChild();

        const ImVec2 available = ImGui::GetContentRegionAvail();
        const float leftWidth = 220.0f;
        const float rightWidth = 280.0f;
        const float browserHeight = 180.0f;

        ImGui::BeginChild("Outliner", ImVec2(leftWidth, available.y - browserHeight), true);
        ImGui::TextDisabled("WORLD OUTLINER"); ImGui::Separator();
        static int selectedObject = 0;
        const char* objects[] = {"DirectionalLight", "Cube", "Camera"};
        for (int i = 0; i < 3; ++i) {
            if (ImGui::Selectable(objects[i], i == selectedObject, ImGuiSelectableFlags_SpanAllColumns)) selectedObject = i;
        }
        ImGui::EndChild();

        ImGui::SameLine();
        ImGui::BeginChild("Center", ImVec2(available.x - leftWidth - rightWidth - 8.0f, available.y - browserHeight), true);
        ImGui::TextDisabled("VIEWPORT"); ImGui::SameLine();
        if (wireframe) ImGui::TextDisabled("Wireframe");
        else ImGui::TextDisabled("Shaded");

        ImVec2 imageSize = ImGui::GetContentRegionAvail();
        if (imageSize.x < 1.0f) imageSize.x = 1.0f;
        if (imageSize.y < 1.0f) imageSize.y = 1.0f;

        if (viewportTexture.texture.width != static_cast<int>(imageSize.x) || viewportTexture.texture.height != static_cast<int>(imageSize.y)) {
            UnloadRenderTexture(viewportTexture);
            viewportTexture = LoadRenderTexture(static_cast<int>(imageSize.x), static_cast<int>(imageSize.y));
        }

        bool viewportHovered = ImGui::IsWindowHovered();
        if (viewportHovered) {
            if (IsMouseButtonDown(MOUSE_BUTTON_MIDDLE)) UpdateCamera(&camera, CAMERA_ORBITAL);
            else if (IsKeyDown(KEY_LEFT_ALT) && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) UpdateCamera(&camera, CAMERA_ORBITAL);
            camera.fovy -= GetMouseWheelMove() * 2.0f;
            if (camera.fovy < 10.0f) camera.fovy = 10.0f;
            if (camera.fovy > 120.0f) camera.fovy = 120.0f;
        }

        BeginTextureMode(viewportTexture);
        ClearBackground(Color{42, 45, 52, 255});
        BeginMode3D(camera);
        DrawGrid(20, 1.0f);
        DrawCube({0.0f, 0.5f, 0.0f}, 1.0f, 1.0f, 1.0f, Fade(SKYBLUE, 0.95f));
        if (wireframe) {
            DrawCubeWires({0.0f, 0.5f, 0.0f}, 1.0f, 1.0f, 1.0f, DARKBLUE);
        } else {
            DrawCubeWires({0.0f, 0.5f, 0.0f}, 1.0f, 1.0f, 1.0f, Fade(DARKBLUE, 0.45f));
        }
        DrawLine3D({0,0,0}, {2,0,0}, RED);
        DrawLine3D({0,0,0}, {0,2,0}, GREEN);
        DrawLine3D({0,0,0}, {0,0,2}, BLUE);
        EndMode3D();
        EndTextureMode();

        rlImGuiImageRenderTextureFit(&viewportTexture, true);
        ImGui::EndChild();

        ImGui::SameLine();
        ImGui::BeginChild("Details", ImVec2(0, available.y - browserHeight), true);
        ImGui::TextDisabled("DETAILS / INSPECTOR"); ImGui::Separator();
        const char* names[] = {"DirectionalLight", "Cube", "Camera"};
        ImGui::Text("Name: %s", names[selectedObject]);
        ImGui::Separator();
        static float position[3] = {0.0f, 0.5f, 0.0f};
        static float rotation[3] = {0.0f, 0.0f, 0.0f};
        static float scale[3] = {1.0f, 1.0f, 1.0f};
        ImGui::DragFloat3("Position", position, 0.1f);
        ImGui::DragFloat3("Rotation", rotation, 0.1f);
        ImGui::DragFloat3("Scale", scale, 0.1f);
        ImGui::Separator();
        ImGui::TextDisabled("Components");
        ImGui::BulletText(selectedObject == 1 ? "MeshRenderer" : selectedObject == 2 ? "CameraComponent" : "LightComponent");
        ImGui::Button("Add Component", ImVec2(-1, 0));
        ImGui::EndChild();

        ImGui::BeginChild("ContentBrowser", ImVec2(0, 0), true);
        ImGui::TextDisabled("CONTENT BROWSER"); ImGui::SameLine();
        static char searchText[128] = "";
        ImGui::SetNextItemWidth(220.0f);
        ImGui::InputTextWithHint("##SearchAssets", "Search assets", searchText, IM_ARRAYSIZE(searchText));
        ImGui::Separator();
        ImGui::Columns(6, "AssetGrid", false);
        const char* folders[] = {"Models", "Textures", "Materials", "Scenes", "Sounds", "Scripts"};
        for (int i = 0; i < 6; ++i) {
            ImGui::BeginGroup();
            ImGui::Button("###folder", ImVec2(68, 68));
            ImGui::Text("%s", folders[i]);
            ImGui::EndGroup();
            ImGui::NextColumn();
        }
        ImGui::Columns(1);
        ImGui::EndChild();

        ImGui::End();
        rlImGuiEnd();

        EndDrawing();
    }

    UnloadRenderTexture(viewportTexture);
}

void Application::DrawFrame() {}

}
