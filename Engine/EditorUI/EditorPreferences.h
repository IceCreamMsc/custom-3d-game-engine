#pragma once

#include "Engine/EditorUI/EditorTheme.h"

#include <string>

namespace Engine::EditorUI {

struct EditorLayoutSettings {
    float outlinerWidth = 255.0f;
    float inspectorWidth = 310.0f;
    float bottomHeight = 230.0f;
    float assetTileSize = 100.0f;
    bool showOutliner = true;
    bool showInspector = true;
    bool showBottomPanel = true;
    bool assetGridView = true;
    int bottomTab = 0;
};

struct EditorPreferences {
    ThemeSettings theme;
    EditorLayoutSettings layout;
};

bool LoadPreferences(EditorPreferences& preferences, std::string& error);
bool SavePreferences(const EditorPreferences& preferences, std::string& error);
bool PreferencesEqual(const EditorPreferences& lhs, const EditorPreferences& rhs);

}
