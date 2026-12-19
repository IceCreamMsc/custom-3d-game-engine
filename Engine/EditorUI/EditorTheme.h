#pragma once

namespace Engine::EditorUI {

enum class ThemeMode {
    Dark,
    Light
};

struct ThemeSettings {
    ThemeMode mode = ThemeMode::Dark;
    float accent[3] = {0.545f, 0.471f, 0.965f};
};

void ApplyTheme(const ThemeSettings& settings);
bool DrawSplitter(const char* id, bool vertical, float* size, float minimum,
    float maximum, float thickness = 5.0f);

}
