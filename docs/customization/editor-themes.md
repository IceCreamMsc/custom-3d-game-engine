# Editor Themes

Themes are stored in `ThemeSettings` and applied by `EditorUI::ApplyTheme`.

## Mode

`ThemeMode::Dark` and `ThemeMode::Light` are the built-in modes.

## Available colors

| Setting | Array |
|---|---|
| Accent | `accent[3]` |
| Main background | `mainBackground[3]` |
| Panel background | `panelBackground[3]` |
| Control background | `secondaryBackground[3]` |
| Text | `text[3]` |
| Border | `border[3]` |

Each component is a float from 0.0 to 1.0.

## Apply in C++

```cpp
Engine::EditorUI::ThemeSettings theme;
theme.mode = Engine::EditorUI::ThemeMode::Dark;
theme.accent[0] = 0.30f;
theme.accent[1] = 0.65f;
theme.accent[2] = 1.00f;
Engine::EditorUI::ApplyTheme(theme);
```
