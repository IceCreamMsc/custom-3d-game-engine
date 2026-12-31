#include "Engine/EditorUI/EditorPreferences.h"

#include "imgui.h"

#include <chrono>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

namespace {

bool Check(bool condition, const char* message) {
    if (!condition) std::cerr << message << '\n';
    return condition;
}

bool Near(float value, int level) {
    return std::fabs(value - static_cast<float>(level) / 255.0f) < 0.003f;
}

bool Near(const ImVec4& color, int red, int green, int blue) {
    return Near(color.x, red) && Near(color.y, green) && Near(color.z, blue);
}

bool Near(const float (&color)[3], int red, int green, int blue) {
    return Near(color[0], red) && Near(color[1], green) && Near(color[2], blue);
}

struct TempDirectoryCleanup {
    std::filesystem::path path;

    ~TempDirectoryCleanup() {
        std::error_code error;
        std::filesystem::remove_all(path, error);
    }
};

bool SetPreferencesDirectory(const std::filesystem::path& path) {
#ifdef _WIN32
    return _putenv_s("APPDATA", path.string().c_str()) == 0;
#else
    unsetenv("APPDATA");
    return setenv("XDG_CONFIG_HOME", path.string().c_str(), 1) == 0;
#endif
}

std::filesystem::path PreferencesFile(const std::filesystem::path& directory) {
#ifdef _WIN32
    return directory / "Custom3DGameEngine" / "editor-settings.json";
#else
    return directory / "custom-3d-game-engine" / "editor-settings.json";
#endif
}

}

int main() {
    const std::filesystem::path testDirectory =
        std::filesystem::temp_directory_path() /
        ("custom-3d-game-engine-preferences-" +
            std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    const TempDirectoryCleanup cleanup{testDirectory};
    if (!Check(SetPreferencesDirectory(testDirectory), "Could not set test preferences directory.")) {
        return 1;
    }

    Engine::EditorUI::EditorPreferences expected;
    expected.theme.mode = Engine::EditorUI::ThemeMode::Light;
    expected.theme.useCustomColors = true;
    expected.theme.accent[0] = 0.3f;
    expected.theme.panelBackground[1] = 0.4f;
    expected.layout.explorerHeight = 290.0f;
    expected.layout.inspectorWidth = 345.0f;
    expected.layout.bottomHeight = 280.0f;
    expected.layout.assetTileSize = 125.0f;
    expected.layout.showOutliner = false;
    expected.layout.showBottomPanel = false;
    expected.layout.assetGridView = false;
    expected.layout.bottomTab = 2;

    std::string error;
    if (!Check(Engine::EditorUI::SavePreferences(expected, error), error.c_str())) return 1;

    Engine::EditorUI::EditorPreferences loaded;
    if (!Check(Engine::EditorUI::LoadPreferences(loaded, error), error.c_str())) return 1;
    if (!Check(Engine::EditorUI::PreferencesEqual(expected, loaded),
            "Saved editor preferences did not round-trip.")) return 1;

    const std::filesystem::path preferenceFile = PreferencesFile(testDirectory);
    {
        std::ofstream purple(preferenceFile, std::ios::trunc);
        purple << R"({"version":1,"theme":{"mode":"dark","useCustomColors":false,)"
               << R"("accent":[0.53,0.78,0.96],"mainBackground":[0.09,0.02,0.16],)"
               << R"("panelBackground":[0.12,0.05,0.18],"secondaryBackground":[0.16,0.08,0.22],)"
               << R"("text":[0.95,0.96,0.98],"border":[0.30,0.32,0.38]},"layout":{}})";
    }
    Engine::EditorUI::EditorPreferences upgraded;
    if (!Check(Engine::EditorUI::LoadPreferences(upgraded, error), error.c_str())) return 1;
    if (!Check(Engine::EditorUI::PreferencesEqual(upgraded, Engine::EditorUI::EditorPreferences{}),
            "The old purple default theme was not upgraded.")) return 1;
    const Engine::EditorUI::ThemeSettings defaults;
    if (!Check(Near(defaults.accent, 0, 112, 224), "The default accent is not UE5 blue.")) return 1;
    if (!Check(Near(defaults.mainBackground, 21, 21, 21) && Near(defaults.panelBackground, 36, 36, 36) &&
            Near(defaults.secondaryBackground, 15, 15, 15) && Near(defaults.text, 192, 192, 192),
            "The default palette is not the UE5 one.")) return 1;

    ImGui::CreateContext();
    Engine::EditorUI::ApplyTheme(defaults);
    const ImVec4* colors = ImGui::GetStyle().Colors;
    const bool applied = Near(colors[ImGuiCol_WindowBg], 21, 21, 21) &&
        Near(colors[ImGuiCol_ChildBg], 36, 36, 36) && Near(colors[ImGuiCol_FrameBg], 15, 15, 15) &&
        Near(colors[ImGuiCol_Button], 56, 56, 56) && Near(colors[ImGuiCol_ButtonActive], 0, 112, 224) &&
        Near(colors[ImGuiCol_Header], 0, 112, 224);
    ImGui::DestroyContext();
    if (!Check(applied, "ApplyTheme does not use the UE5 colors.")) return 1;

    {
        std::ofstream studio(preferenceFile, std::ios::trunc);
        studio << R"({"version":1,"theme":{"mode":"dark","useCustomColors":false,)"
               << R"("accent":[0.0,0.635,1.0],"mainBackground":[0.18,0.18,0.18],)"
               << R"("panelBackground":[0.18,0.18,0.18],"secondaryBackground":[0.145,0.145,0.145],)"
               << R"("text":[0.8,0.8,0.8],"border":[0.133,0.133,0.133]},"layout":{}})";
    }
    Engine::EditorUI::EditorPreferences fromStudio;
    if (!Check(Engine::EditorUI::LoadPreferences(fromStudio, error), error.c_str())) return 1;
    if (!Check(Engine::EditorUI::PreferencesEqual(fromStudio, Engine::EditorUI::EditorPreferences{}),
            "The saved studio default theme was not upgraded.")) return 1;
    {
        std::ofstream custom(preferenceFile, std::ios::trunc);
        custom << R"({"version":1,"theme":{"mode":"dark","accent":[0.9,0.2,0.2],)"
               << R"("mainBackground":[0.09,0.02,0.16]},"layout":{}})";
    }
    Engine::EditorUI::EditorPreferences custom;
    if (!Check(Engine::EditorUI::LoadPreferences(custom, error), error.c_str())) return 1;
    if (!Check(std::fabs(custom.theme.accent[0] - 0.9f) < 0.001f,
            "A user-chosen accent was overwritten.")) return 1;
    {
        std::ofstream invalid(preferenceFile, std::ios::trunc);
        invalid << "{ invalid json";
    }
    Engine::EditorUI::EditorPreferences unchanged;
    const bool loadedInvalid = Engine::EditorUI::LoadPreferences(unchanged, error);
    if (!Check(!loadedInvalid && !error.empty(),
            "Invalid preferences did not report a load error.")) return 1;
    if (!Check(Engine::EditorUI::PreferencesEqual(
            unchanged, Engine::EditorUI::EditorPreferences{}),
            "Invalid preferences partially changed the active settings.")) return 1;

    return 0;
}
