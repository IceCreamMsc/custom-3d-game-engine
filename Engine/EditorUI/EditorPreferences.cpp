#include "Engine/EditorUI/EditorPreferences.h"

#include <nlohmann/json.hpp>

#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>

namespace Engine::EditorUI {
namespace {

using Json = nlohmann::json;

std::filesystem::path PreferencesFilePath() {
    // Windows uses APPDATA; the fallbacks keep the same JSON format portable.
    if (const char* appData = std::getenv("APPDATA"); appData != nullptr && *appData != '\0') {
        return std::filesystem::path(appData) / "Custom3DGameEngine" / "editor-settings.json";
    }
    if (const char* configHome = std::getenv("XDG_CONFIG_HOME");
        configHome != nullptr && *configHome != '\0') {
        return std::filesystem::path(configHome) / "custom-3d-game-engine" / "editor-settings.json";
    }
    if (const char* home = std::getenv("HOME"); home != nullptr && *home != '\0') {
        return std::filesystem::path(home) / ".config" / "custom-3d-game-engine" / "editor-settings.json";
    }
    return std::filesystem::current_path() / ".custom-3d-game-engine-settings.json";
}

Json ToJson(const float (&value)[3]) {
    return Json::array({value[0], value[1], value[2]});
}

void ReadColor(const Json& source, const char* key, float (&destination)[3]) {
    if (!source.contains(key)) return;
    const Json& value = source.at(key);
    if (!value.is_array() || value.size() != 3) {
        throw Json::type_error::create(302, std::string("Expected three color components for ") + key, &value);
    }
    for (std::size_t i = 0; i < 3; ++i) {
        const float component = value.at(i).get<float>();
        if (!std::isfinite(component) || component < 0.0f || component > 1.0f) {
            throw Json::out_of_range::create(401, std::string("Invalid color component for ") + key, &value);
        }
        destination[i] = component;
    }
}

bool MatchesColor(const float (&value)[3], float red, float green, float blue) {
    return std::fabs(value[0] - red) < 0.001f && std::fabs(value[1] - green) < 0.001f &&
        std::fabs(value[2] - blue) < 0.001f;
}

void UpgradeOldDefaultTheme(ThemeSettings& theme) {
    const bool purple = MatchesColor(theme.accent, 0.53f, 0.78f, 0.96f) &&
        MatchesColor(theme.mainBackground, 0.09f, 0.02f, 0.16f);
    const bool studio = MatchesColor(theme.accent, 0.0f, 0.635f, 1.0f) &&
        MatchesColor(theme.mainBackground, 0.18f, 0.18f, 0.18f);
    if (theme.useCustomColors || (!purple && !studio)) return;
    const ThemeMode mode = theme.mode;
    theme = ThemeSettings{};
    theme.mode = mode;
}

bool ValidLayout(const EditorLayoutSettings& layout) {
    return std::isfinite(layout.explorerHeight) && layout.explorerHeight >= 80.0f &&
        layout.explorerHeight <= 2000.0f &&
        std::isfinite(layout.inspectorWidth) && layout.inspectorWidth >= 120.0f &&
        layout.inspectorWidth <= 1200.0f &&
        std::isfinite(layout.bottomHeight) && layout.bottomHeight >= 80.0f &&
        layout.bottomHeight <= 1200.0f &&
        std::isfinite(layout.assetTileSize) && layout.assetTileSize >= 32.0f &&
        layout.assetTileSize <= 512.0f &&
        layout.bottomTab >= 0 && layout.bottomTab <= 3;
}

bool EqualColor(const float (&lhs)[3], const float (&rhs)[3]) {
    for (std::size_t i = 0; i < 3; ++i) {
        if (lhs[i] != rhs[i]) return false;
    }
    return true;
}

}

bool LoadPreferences(EditorPreferences& preferences, std::string& error) {
    // Load into a local copy, then replace preferences only after every value
    // has passed validation.
    error.clear();
    const std::filesystem::path path = PreferencesFilePath();
    std::error_code fileError;
    const bool exists = std::filesystem::exists(path, fileError);
    if (fileError) {
        error = "Could not check editor preferences: " + fileError.message();
        return false;
    }
    if (!exists) return true;

    std::ifstream input(path);
    if (!input) {
        error = "Could not open editor preferences: " + path.string();
        return false;
    }

    try {
        const Json root = Json::parse(input);
        if (root.value("version", 0) != 1) {
            error = "Unsupported editor preferences version in " + path.string();
            return false;
        }
        EditorPreferences loaded = preferences;
        const Json& theme = root.at("theme");
        const std::string mode = theme.value("mode", "dark");
        if (mode == "dark") loaded.theme.mode = ThemeMode::Dark;
        else if (mode == "light") loaded.theme.mode = ThemeMode::Light;
        else {
            error = "Invalid theme mode in " + path.string();
            return false;
        }
        loaded.theme.useCustomColors = theme.value("useCustomColors", false);
        ReadColor(theme, "accent", loaded.theme.accent);
        ReadColor(theme, "mainBackground", loaded.theme.mainBackground);
        ReadColor(theme, "panelBackground", loaded.theme.panelBackground);
        ReadColor(theme, "secondaryBackground", loaded.theme.secondaryBackground);
        ReadColor(theme, "text", loaded.theme.text);
        ReadColor(theme, "border", loaded.theme.border);
        UpgradeOldDefaultTheme(loaded.theme);

        const Json& layout = root.at("layout");
        loaded.layout.explorerHeight = layout.value("explorerHeight", loaded.layout.explorerHeight);
        loaded.layout.inspectorWidth = layout.value("inspectorWidth", loaded.layout.inspectorWidth);
        loaded.layout.bottomHeight = layout.value("bottomHeight", loaded.layout.bottomHeight);
        loaded.layout.assetTileSize = layout.value("assetTileSize", loaded.layout.assetTileSize);
        loaded.layout.showOutliner = layout.value("showOutliner", loaded.layout.showOutliner);
        loaded.layout.showInspector = layout.value("showInspector", loaded.layout.showInspector);
        loaded.layout.showBottomPanel = layout.value("showBottomPanel", loaded.layout.showBottomPanel);
        loaded.layout.assetGridView = layout.value("assetGridView", loaded.layout.assetGridView);
        loaded.layout.bottomTab = layout.value("bottomTab", loaded.layout.bottomTab);
        if (!ValidLayout(loaded.layout)) {
            error = "Invalid editor layout values in " + path.string();
            return false;
        }
        preferences = loaded;
        return true;
    } catch (const Json::exception& exception) {
        error = "Could not read editor preferences: " + std::string(exception.what());
        return false;
    }
}

bool SavePreferences(const EditorPreferences& preferences, std::string& error) {
    // Write a temporary file first, then replace the real preferences file.
    error.clear();
    if (!ValidLayout(preferences.layout)) {
        error = "Editor layout values are outside the supported range.";
        return false;
    }

    const std::filesystem::path path = PreferencesFilePath();
    std::error_code directoryError;
    std::filesystem::create_directories(path.parent_path(), directoryError);
    if (directoryError) {
        error = "Could not create editor settings directory: " + directoryError.message();
        return false;
    }

    const ThemeSettings& theme = preferences.theme;
    const EditorLayoutSettings& layout = preferences.layout;
    const Json root = {
        {"version", 1},
        {"theme", {
            {"mode", theme.mode == ThemeMode::Dark ? "dark" : "light"},
            {"accent", ToJson(theme.accent)},
            {"useCustomColors", theme.useCustomColors},
            {"mainBackground", ToJson(theme.mainBackground)},
            {"panelBackground", ToJson(theme.panelBackground)},
            {"secondaryBackground", ToJson(theme.secondaryBackground)},
            {"text", ToJson(theme.text)},
            {"border", ToJson(theme.border)}
        }},
        {"layout", {
            {"explorerHeight", layout.explorerHeight},
            {"inspectorWidth", layout.inspectorWidth},
            {"bottomHeight", layout.bottomHeight},
            {"assetTileSize", layout.assetTileSize},
            {"showOutliner", layout.showOutliner},
            {"showInspector", layout.showInspector},
            {"showBottomPanel", layout.showBottomPanel},
            {"assetGridView", layout.assetGridView},
            {"bottomTab", layout.bottomTab}
        }}
    };

    const std::filesystem::path temporaryPath = path.string() + ".tmp";
    {
        std::ofstream output(temporaryPath, std::ios::trunc);
        if (!output) {
            error = "Could not write editor preferences: " + temporaryPath.string();
            return false;
        }
        output << root.dump(2) << '\n';
        if (!output) {
            error = "Could not finish writing editor preferences: " + temporaryPath.string();
            return false;
        }
    }

    std::error_code renameError;
    std::filesystem::rename(temporaryPath, path, renameError);
    if (renameError) {
        std::error_code removeError;
        std::filesystem::remove(path, removeError);
        renameError.clear();
        std::filesystem::rename(temporaryPath, path, renameError);
    }
    if (renameError) {
        error = "Could not replace editor preferences: " + renameError.message();
        return false;
    }
    return true;
}

bool PreferencesEqual(const EditorPreferences& lhs, const EditorPreferences& rhs) {
    const ThemeSettings& leftTheme = lhs.theme;
    const ThemeSettings& rightTheme = rhs.theme;
    const EditorLayoutSettings& leftLayout = lhs.layout;
    const EditorLayoutSettings& rightLayout = rhs.layout;
    return leftTheme.mode == rightTheme.mode &&
        leftTheme.useCustomColors == rightTheme.useCustomColors &&
        EqualColor(leftTheme.accent, rightTheme.accent) &&
        EqualColor(leftTheme.mainBackground, rightTheme.mainBackground) &&
        EqualColor(leftTheme.panelBackground, rightTheme.panelBackground) &&
        EqualColor(leftTheme.secondaryBackground, rightTheme.secondaryBackground) &&
        EqualColor(leftTheme.text, rightTheme.text) &&
        EqualColor(leftTheme.border, rightTheme.border) &&
        leftLayout.explorerHeight == rightLayout.explorerHeight &&
        leftLayout.inspectorWidth == rightLayout.inspectorWidth &&
        leftLayout.bottomHeight == rightLayout.bottomHeight &&
        leftLayout.assetTileSize == rightLayout.assetTileSize &&
        leftLayout.showOutliner == rightLayout.showOutliner &&
        leftLayout.showInspector == rightLayout.showInspector &&
        leftLayout.showBottomPanel == rightLayout.showBottomPanel &&
        leftLayout.assetGridView == rightLayout.assetGridView &&
        leftLayout.bottomTab == rightLayout.bottomTab;
}

}
