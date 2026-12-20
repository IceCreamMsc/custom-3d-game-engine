# Editor Layout

## Persisted layout fields

| Field | Default | Valid range |
|---|---:|---|
| `outlinerWidth` | 255 | 120 to 1200 |
| `inspectorWidth` | 310 | 120 to 1200 |
| `bottomHeight` | 230 | 80 to 1200 |
| `assetTileSize` | 100 | 32 to 512 |
| `showOutliner` | true | boolean |
| `showInspector` | true | boolean |
| `showBottomPanel` | true | boolean |
| `assetGridView` | true | boolean |
| `bottomTab` | 0 | 0 to 3 |

## Save and reset

Use **View > Save Layout** or **View > Reset Layout**. Preferences are saved
automatically after layout/theme changes with a short debounce.

## Preferences path

Windows:

```text
%APPDATA%\Custom3DGameEngine\editor-settings.json
```

Non-Windows fallbacks use `XDG_CONFIG_HOME`, `HOME/.config`, or the project directory.
