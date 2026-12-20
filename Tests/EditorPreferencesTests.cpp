#include "Engine/EditorUI/EditorPreferences.h"

#include <chrono>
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
    expected.layout.outlinerWidth = 290.0f;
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
