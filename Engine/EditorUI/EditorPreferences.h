#pragma once

#include "Engine/EditorUI/EditorTheme.h"

#include <string>

namespace Engine::EditorUI {

/// @brief Persisted panel and browser layout settings.
struct EditorLayoutSettings {
    float explorerHeight = 300.0f;
    float inspectorWidth = 310.0f;
    float bottomHeight = 230.0f;
    float assetTileSize = 100.0f;
    bool showOutliner = true;
    bool showInspector = true;
    bool showBottomPanel = true;
    bool assetGridView = true;
    int bottomTab = 0;
};

/// @brief Complete editor preference state stored in app config JSON.
struct EditorPreferences {
    ThemeSettings theme;
    EditorLayoutSettings layout;
};

bool LoadPreferences(EditorPreferences& preferences, std::string& error);
/// @brief Saves layout and theme preferences to the platform app-config location.
bool SavePreferences(const EditorPreferences& preferences, std::string& error);
/// @brief Compares all persisted theme and layout fields.
bool PreferencesEqual(const EditorPreferences& lhs, const EditorPreferences& rhs);

}
