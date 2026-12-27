#include "Engine/Core/Application.h"
#include "Engine/EditorUI/EditorPreferences.h"
#include "Engine/EditorUI/EditorTheme.h"
#include "Engine/EditorUI/LuaScriptWorkspace.h"
#include "Engine/Scripting/ScriptRuntime.h"
#include "Engine/Serialization/SceneSerializer.h"
#include "Engine/EditorUI/EditorUI.h"
#include "imgui.h"
#include "raylib.h"
#include "rlImGui.h"
#include "rlgl.h"
#include "raymath.h"

#include <algorithm>
#include <cctype>
#include <cfloat>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <functional>
#include <memory>
#include <regex>
#include <string>
#include <system_error>
#include <vector>


namespace Engine {
namespace {
//
// =============================================================================
// PREMIUM AAA GAME ENGINE UI DESIGN SYSTEM
// =============================================================================
// Visual identity: Deep graphite matte black with electric blue accents
// Spacing system: 8px baseline grid
// Elevation: Glass-like panels with subtle shadows
// Typography: Refined, consistent hierarchy
//

// --- Primary Color Palette (Normalized RGB 0-1) ---

// Deep Graphite Base (main background)
constexpr float kMainBackground[4] = {0.090f, 0.102f, 0.122f, 1.0f};

// Matte Black Surfaces
constexpr float kMatteBlack[4] = {0.070f, 0.080f, 0.100f, 1.0f};

// Panel Background (slightly lighter than main)
constexpr float kPanelBackground[4] = {0.12f, 0.13f, 0.15f, 1.0f};

// Secondary Panel (cards, frames)
constexpr float kSecondaryBackground[4] = {0.16f, 0.17f, 0.19f, 1.0f};

// Translucent overlay for glass effect
constexpr float kGlassBackground[4] = {0.15f, 0.17f, 0.21f, 0.65f};

// --- Accent & Highlight Colors ---

// Electric Blue Accent (primary action, highlights)
constexpr float kElectricBlue[4] = {0.53f, 0.78f, 0.96f, 1.0f};

// Sapphire Blue (secondary accents, links)
constexpr float kSapphireBlue[4] = {0.45f, 0.65f, 0.85f, 1.0f};

// Amber Warning (warnings, errors)
constexpr float kAmberWarning[4] = {1.0f, 0.85f, 0.2f, 1.0f};

// Emerald Green (success, positive feedback)
constexpr float kEmeraldGreen[4] = {0.27f, 0.78f, 0.55f, 1.0f};

// --- Text Colors ---

// Primary text (high legibility)
constexpr float kPrimaryText[4] = {0.90f, 0.91f, 0.93f, 1.0f};

// Secondary text (muted, disabled)
constexpr float kSecondaryText[4] = {0.65f, 0.67f, 0.70f, 1.0f};

// Muted text (placeholders, hints)
constexpr float kMutedText[4] = {0.5f, 0.52f, 0.57f, 1.0f};

// --- Border & Separator Colors ---

// Subtle border
constexpr float kBorder[4] = {0.22f, 0.23f, 0.26f, 1.0f};

// Divider line
constexpr float kDivider[4] = {0.220f, 0.240f, 0.280f, 1.0f};

// Focus ring
constexpr float kFocusRing[4] = {0.350f, 0.520f, 0.950f, 1.0f};

// --- Background Gradients (for panel depth) ---

// Top-to-bottom subtle gradient start/end
constexpr float kGradientStart[4] = {0.100f, 0.115f, 0.140f, 1.0f};
constexpr float kGradientEnd[4] = {0.080f, 0.095f, 0.115f, 1.0f};

// --- Shadow & Elevation ---

// Panel shadow (soft, realistic)
constexpr float kPanelShadow[4] = {0.0f, 0.0f, 0.0f, 0.45f};

// Glow effect for active elements
constexpr float kGlow[4] = {0.3f, 0.5f, 1.0f, 0.35f};

// --- Icon & Accent Opacities ---

// Default icon tint
constexpr float kIconTint[4] = {0.700f, 0.720f, 0.780f, 1.0f};

// Hover state accent
constexpr float kHoverAccent[4] = {0.280f, 0.560f, 1.0f, 0.18f};

// --- Spacing Constants (8px Grid System) ---

// Base spacing unit
constexpr float kBaseSpacing = 8.0f;

// Double spacing
constexpr float kSpacing2x = 16.0f;

// Triple spacing
constexpr float kSpacing3x = 24.0f;

// Quadruple spacing
constexpr float kSpacing4x = 32.0f;

// Panel padding horizontal
constexpr float kPanelPaddingH = 12.0f;

// Panel padding vertical
constexpr float kPanelPaddingV = 16.0f;

// Button height
constexpr float kButtonHeight = 32.0f;

// Button min width
constexpr float kButtonMinWidth = 80.0f;

// --- Corner Radius ---

// Small radius (buttons, inputs)
constexpr float kCornerRadiusSmall = 4.0f;

// Medium radius (panels, cards)
constexpr float kCornerRadiusMedium = 6.0f;

// Large radius (windows, modals)
constexpr float kCornerRadiusLarge = 8.0f;

// --- Timing & Transitions ---

// Fast transition (hover, focus)
constexpr float kTransitionFast = 0.15f;

// Medium transition (panel open/close)
constexpr float kTransitionMedium = 0.25f;

// Slow transition (theme change)
constexpr float kTransitionSlow = 0.35f;

// ============================================================================
// DERIVED COLORS & STYLES (computed at theme application time)
// ============================================================================

// Disabled text color (from primary)
constexpr float kDisabledText[4] = {0.350f, 0.370f, 0.420f, 1.0f};

// Selected item bg (list/outliner)
constexpr float kSelectedBg[4] = {0.220f, 0.320f, 0.580f, 0.35f};

// Hover row bg
constexpr float kHoverRow[4] = {0.250f, 0.300f, 0.400f, 0.8f};

// ============================================================================
// END DESIGN SYSTEM
// ============================================================================
//

// Scene/editor defaults and text icons are kept in this anonymous namespace
// because they are implementation details of Application.
constexpr const char* DefaultScenePath = "Assets/Scenes/Untitled.scene.json";
constexpr float RightDragThreshold = 5.0f;
constexpr const char* ICON_TEXT_REFRESH = "\u21BB";
constexpr const char* ICON_TEXT_FOLDER = "\u25A3";
constexpr const char* ICON_TEXT_SCENE = "\u25C8";
constexpr const char* ICON_TEXT_CODE = "\u25A4";
constexpr const char* ICON_TEXT_IMAGE = "\u25A7";
constexpr const char* ICON_TEXT_DOCUMENT = "\u25AD";
constexpr const char* ICON_TEXT_FILE = "\u25AB";
constexpr const char* ICON_TEXT_SEARCH = "\u2315";
constexpr const char* ICON_TEXT_EMPTY = "\u25CE";
constexpr const char* ICON_TEXT_CUBE = "\u25A6";
constexpr const char* ICON_TEXT_SPHERE = "\u25C9";
constexpr const char* ICON_TEXT_PLANE = "\u25AC";

// --- Icon library -------------------------------------------------------
// Icons are PNG files in Assets/Icons (for example Assets/Icons/folder.png).
// A missing file falls back to the Unicode symbol so the editor still works.
enum class Icon {
    Refresh, Folder, Scene, Code, Image, Document, File, Search, Empty,
    Cube, Sphere, Plane, Count
};

struct IconSlot {
    const char* fileName;
    const char* fallback;
    Texture2D texture{};
    bool loaded = false;
};

IconSlot g_icons[static_cast<int>(Icon::Count)] = {
    {"refresh", ICON_TEXT_REFRESH},   {"folder", ICON_TEXT_FOLDER},
    {"scene", ICON_TEXT_SCENE},       {"code", ICON_TEXT_CODE},
    {"image", ICON_TEXT_IMAGE},       {"document", ICON_TEXT_DOCUMENT},
    {"file", ICON_TEXT_FILE},         {"search", ICON_TEXT_SEARCH},
    {"empty", ICON_TEXT_EMPTY},       {"cube", ICON_TEXT_CUBE},
    {"sphere", ICON_TEXT_SPHERE},     {"plane", ICON_TEXT_PLANE},
};

void UnloadIcons() {
    for (IconSlot& slot : g_icons) {
        if (slot.loaded) UnloadTexture(slot.texture);
        slot.texture = Texture2D{};
        slot.loaded = false;
    }
}

/// Loads every PNG from Assets/Icons. Call after the window/GL context exists.
void LoadIcons() {
    UnloadIcons();
    const std::filesystem::path candidates[] = {
        std::filesystem::current_path() / "Assets" / "Icons",
        std::filesystem::current_path() / "Icons"
    };
    for (const std::filesystem::path& folder : candidates) {
        std::error_code error;
        if (!std::filesystem::is_directory(folder, error) || error) continue;
        for (IconSlot& slot : g_icons) {
            if (slot.loaded) continue;
            const std::filesystem::path file = folder / (std::string(slot.fileName) + ".png");
            if (!std::filesystem::is_regular_file(file, error) || error) continue;
            const Texture2D texture = LoadTexture(file.string().c_str());
            if (texture.id == 0) continue;
            SetTextureFilter(texture, TEXTURE_FILTER_BILINEAR);
            slot.texture = texture;
            slot.loaded = true;
        }
    }
}

void DrawIconAt(Icon icon, ImVec2 min, float size, ImU32 tint = IM_COL32_WHITE) {
    const IconSlot& slot = g_icons[static_cast<int>(icon)];
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    if (slot.loaded) {
        drawList->AddImage((ImTextureID)(uintptr_t)slot.texture.id,
            min, ImVec2(min.x + size, min.y + size), ImVec2(0, 0), ImVec2(1, 1), tint);
        return;
    }
    const ImVec2 textSize = ImGui::CalcTextSize(slot.fallback);
    const ImU32 color = tint == IM_COL32_WHITE ? ImGui::GetColorU32(ImGuiCol_Text) : tint;
    drawList->AddText(ImVec2(min.x + (size - textSize.x) * 0.5f,
        min.y + (size - textSize.y) * 0.5f), color, slot.fallback);
}

/// Tree node with an icon in front of the label. Returns the same open state
/// as ImGui::TreeNodeEx, and IsItemClicked()/IsItemHovered() still apply to it.
bool IconTreeNode(const char* id, ImGuiTreeNodeFlags flags, Icon icon, const char* label) {
    const ImVec2 start = ImGui::GetCursorScreenPos();
    const float labelOffset = ImGui::GetTreeNodeToLabelSpacing();
    const bool open = ImGui::TreeNodeEx(id, flags, "%s", "");
    const float rowHeight = ImGui::GetItemRectSize().y;
    const float iconSize = ImGui::GetFontSize();
    const float iconX = start.x + labelOffset;
    DrawIconAt(icon, ImVec2(iconX, start.y + (rowHeight - iconSize) * 0.5f), iconSize);
    ImGui::GetWindowDrawList()->AddText(
        ImVec2(iconX + iconSize + 6.0f, start.y + (rowHeight - ImGui::GetTextLineHeight()) * 0.5f),
        ImGui::GetColorU32(ImGuiCol_Text), label);
    return open;
}

/// Button that shows only an icon. The id must start with "##".
bool IconButton(const char* id, Icon icon, ImVec2 size) {
    const bool pressed = ImGui::Button(id, size);
    const ImVec2 min = ImGui::GetItemRectMin();
    const ImVec2 max = ImGui::GetItemRectMax();
    const float iconSize = std::min(max.x - min.x, max.y - min.y) * 0.55f;
    DrawIconAt(icon, ImVec2((min.x + max.x - iconSize) * 0.5f,
        (min.y + max.y - iconSize) * 0.5f), iconSize);
    return pressed;
}

/// Compact icon button that matches the height of ImGui::SmallButton.
bool IconSmallButton(const char* id, Icon icon) {
    const float height = ImGui::GetFontSize();
    return IconButton(id, icon, ImVec2(height + 10.0f, height + 2.0f));
}

/// Non-interactive icon that takes up layout space like a small image.
void IconImage(Icon icon, float size, ImU32 tint = IM_COL32_WHITE) {
    const ImVec2 start = ImGui::GetCursorScreenPos();
    ImGui::Dummy(ImVec2(size, size));
    DrawIconAt(icon, start, size, tint);
}

bool IsHiddenProjectFolder(const std::filesystem::path& path) {
    const std::string name = path.filename().string();
    return name == ".git" || name == ".vs" || name == "build" || name == "Builds";
}

// The text icons above are Unicode geometric symbols that fonts such as
// JetBrains Mono do not contain, so ImGui draws them as boxes. Merging a
// symbol-capable system font into the font that was just added supplies them.
// Call this immediately after adding the font that should receive the glyphs.
void MergeSymbolFallback(ImGuiIO& io, float size) {
    const char* candidates[] = {
        "C:\\Windows\\Fonts\\seguisym.ttf",
        "C:\\Windows\\Fonts\\arialuni.ttf"
    };
    for (const char* path : candidates) {
        if (!std::filesystem::exists(path)) continue;
        ImFontConfig config;
        config.MergeMode = true;
        io.Fonts->AddFontFromFileTTF(path, size, &config);
        return;
    }
}

std::filesystem::path FindProjectFontFolder(const char* folderName) {
    // Font lookup is project-relative and intentionally supports a conventional
    // folder name so users can replace UI or code-editor fonts without C++ edits.
    const std::filesystem::path candidates[] = {
        std::filesystem::current_path() / "Fonts" / folderName,
        std::filesystem::current_path() / "Assets" / "Fonts" / folderName,
        std::filesystem::current_path() / folderName,
        std::filesystem::current_path() / "Assets" / folderName
    };
    for (const std::filesystem::path& candidate : candidates) {
        std::error_code error;
        if (!std::filesystem::is_directory(candidate, error) || error) continue;
        std::vector<std::filesystem::path> files;
        std::filesystem::directory_iterator iterator(
            candidate,
            std::filesystem::directory_options::skip_permission_denied,
            error);
        const std::filesystem::directory_iterator end;
        for (; !error && iterator != end; iterator.increment(error)) {
            std::error_code entryError;
            if (iterator->is_regular_file(entryError) && !entryError) {
                const std::string extension =
                    iterator->path().extension().string();
                std::string lowerExtension = extension;
                std::transform(
                    lowerExtension.begin(), lowerExtension.end(),
                    lowerExtension.begin(),
                    [](unsigned char value) {
                        return static_cast<char>(std::tolower(value));
                    });
                if (lowerExtension == ".ttf" || lowerExtension == ".otf") {
                    files.push_back(iterator->path());
                }
            }
        }
        if (files.empty()) continue;
        std::sort(files.begin(), files.end(),
            [](const std::filesystem::path& lhs,
               const std::filesystem::path& rhs) {
                std::string lhsName = lhs.filename().string();
                std::string rhsName = rhs.filename().string();
                std::transform(lhsName.begin(), lhsName.end(), lhsName.begin(),
                    [](unsigned char value) {
                        return static_cast<char>(std::tolower(value));
                    });
                std::transform(rhsName.begin(), rhsName.end(), rhsName.begin(),
                    [](unsigned char value) {
                        return static_cast<char>(std::tolower(value));
                    });
                const auto preference = [](const std::string& name) {
                    if (name.find("regular") != std::string::npos) return 0;
                    if (name.find("medium") != std::string::npos) return 1;
                    if (name.find("normal") != std::string::npos) return 2;
                    if (name.find("book") != std::string::npos) return 3;
                    return 4;
                };
                const int lhsPreference = preference(lhsName);
                const int rhsPreference = preference(rhsName);
                if (lhsPreference != rhsPreference) {
                    return lhsPreference < rhsPreference;
                }
                return lhsName < rhsName;
            });
        return files.front();
    }
    return {};
}

enum class GizmoMode {
    Translate,
    Rotate,
    Scale
};

void DrawEditorGrid() {
    constexpr int extent = 40;
    for (int coordinate = -extent; coordinate <= extent; ++coordinate) {
        if (coordinate == 0) continue;
        const bool major = coordinate % 5 == 0;
        const unsigned char alpha = major ? 54 : 25;
        const Color color{143, 151, 164, alpha};
        const float value = static_cast<float>(coordinate);
        DrawLine3D({-static_cast<float>(extent), 0.0f, value},
            {static_cast<float>(extent), 0.0f, value}, color);
        DrawLine3D({value, 0.0f, -static_cast<float>(extent)},
            {value, 0.0f, static_cast<float>(extent)}, color);
    }
}

struct GizmoHit {
    int axis = -1;
    float distance = 0.0f;
};

Vector3 AxisVector(int axis) {
    if (axis == 0) return {1.0f, 0.0f, 0.0f};
    if (axis == 1) return {0.0f, 1.0f, 0.0f};
    return {0.0f, 0.0f, 1.0f};
}

Color AxisColor(int axis) {
    if (axis == 0) return RED;
    if (axis == 1) return GREEN;
    return BLUE;
}

float DistanceToSegment(Vector2 point, Vector2 start, Vector2 end) {
    const Vector2 segment = {end.x - start.x, end.y - start.y};
    const float lengthSquared = segment.x * segment.x + segment.y * segment.y;
    if (lengthSquared <= 0.001f) {
        return Vector2Length(Vector2Subtract(point, start));
    }

    const Vector2 offset = {point.x - start.x, point.y - start.y};
    const float t = std::clamp(
        (offset.x * segment.x + offset.y * segment.y) / lengthSquared, 0.0f, 1.0f);
    const Vector2 closest = {start.x + segment.x * t, start.y + segment.y * t};
    return Vector2Length(Vector2Subtract(point, closest));
}

GizmoHit PickGizmoAxis(GizmoMode mode, Vector3 position, float size,
    Camera3D camera, int width, int height, Vector2 mouse) {
    GizmoHit hit{-1, 12.0f};

    for (int axis = 0; axis < 3; ++axis) {
        if (mode != GizmoMode::Rotate) {
            const Vector3 direction = AxisVector(axis);
            const Vector2 start = GetWorldToScreenEx(
                Vector3Add(position, Vector3Scale(direction, size * 0.18f)), camera, width, height);
            const Vector2 end = GetWorldToScreenEx(
                Vector3Add(position, Vector3Scale(direction, size)), camera, width, height);
            const float distance = DistanceToSegment(mouse, start, end);
            if (distance < hit.distance) hit = {axis, distance};
            continue;
        }

        constexpr int segments = 48;
        Vector2 previous = {};
        for (int i = 0; i <= segments; ++i) {
            const float angle = (2.0f * PI * static_cast<float>(i)) / segments;
            Vector3 point = position;
            if (axis == 0) {
                point.y += std::cos(angle) * size;
                point.z += std::sin(angle) * size;
            } else if (axis == 1) {
                point.x += std::cos(angle) * size;
                point.z += std::sin(angle) * size;
            } else {
                point.x += std::cos(angle) * size;
                point.y += std::sin(angle) * size;
            }

            const Vector2 projected = GetWorldToScreenEx(point, camera, width, height);
            if (i > 0) {
                const float distance = DistanceToSegment(mouse, previous, projected);
                if (distance < hit.distance) hit = {axis, distance};
            }
            previous = projected;
        }
    }

    return hit;
}

void DrawTransformGizmo(const GameObject& object, GizmoMode mode, float size) {
    const Vector3 position = object.transform.position;
    if (mode == GizmoMode::Rotate) {
        DrawCircle3D(position, size, {1, 0, 0}, 90.0f, RED);
        DrawCircle3D(position, size, {0, 1, 0}, 90.0f, GREEN);
        DrawCircle3D(position, size, {0, 0, 1}, 90.0f, BLUE);
        return;
    }

    for (int axis = 0; axis < 3; ++axis) {
        const Vector3 direction = AxisVector(axis);
        const Vector3 endpoint = Vector3Add(position, Vector3Scale(direction, size));
        if (mode == GizmoMode::Translate) {
            DrawCylinderEx(position, endpoint, size * 0.012f, size * 0.012f, 6, AxisColor(axis));
            DrawSphere(endpoint, size * 0.045f, AxisColor(axis));
        } else {
            DrawLine3D(position, endpoint, AxisColor(axis));
            DrawCube(endpoint, size * 0.09f, size * 0.09f, size * 0.09f, AxisColor(axis));
        }
    }
}

std::uint64_t PickSceneObject(const Scene& scene, Camera3D camera,
    int width, int height, Vector2 mouse) {
    const Ray ray = GetScreenToWorldRayEx(mouse, camera, width, height);
    float nearestDistance = INFINITY;
    std::uint64_t nearestObjectId = 0;
    for (const GameObject& object : scene.GetObjects()) {
        const float maxScale = std::max({
            std::fabs(object.transform.scale.x),
            std::fabs(object.transform.scale.y),
            std::fabs(object.transform.scale.z), 0.01f});
        float radius = 0.22f;
        if (object.type == ObjectType::Cube) radius = 0.87f;
        else if (object.type == ObjectType::Sphere) radius = 0.5f;
        else if (object.type == ObjectType::Plane) radius = 0.8f;
        const RayCollision collision = GetRayCollisionSphere(
            ray, object.transform.position, radius * maxScale);
        if (collision.hit && collision.distance < nearestDistance) {
            nearestDistance = collision.distance;
            nearestObjectId = object.id;
        }
    }
    return nearestObjectId;
}

void ConfigureEditorStyle() {
    EditorUI::ThemeSettings settings;
    EditorUI::ApplyTheme(settings);
}

void DrawPanelHeading(const char* title, const char* detail = nullptr) {
    const ImVec2 start = ImGui::GetCursorScreenPos();
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    const ImVec4 accent = ImGui::GetStyle().Colors[ImGuiCol_CheckMark];
    drawList->AddRectFilled(
        start, ImVec2(start.x + 2.0f, start.y + ImGui::GetTextLineHeight()),
        ImGui::ColorConvertFloat4ToU32(accent), 1.0f);
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 7.0f);
    ImGui::TextUnformatted(title);
    if (detail != nullptr) {
        ImGui::SameLine();
        ImGui::TextDisabled("%s", detail);
    }
}

bool IsCodeIdentifierCharacter(char value) {
    const unsigned char character = static_cast<unsigned char>(value);
    return std::isalnum(character) != 0 || value == '_';
}

bool FindLuaText(TextEditor& editor, const std::string& query) {
    if (query.empty()) return false;
    const std::string source = editor.GetText();
    const TextEditor::Coordinates cursor = editor.GetCursorPosition();
    std::size_t cursorOffset = 0;
    int currentLine = 0;
    for (std::size_t index = 0; index < source.size() && currentLine < cursor.mLine; ++index) {
        if (source[index] == '\n') ++currentLine;
        cursorOffset = index + 1;
    }
    for (int column = 0; column < cursor.mColumn && cursorOffset < source.size() &&
         source[cursorOffset] != '\n'; ++column, ++cursorOffset) {}

    std::size_t match = source.find(query, cursorOffset);
    if (match == std::string::npos) match = source.find(query);
    if (match == std::string::npos) return false;

    auto coordinateAt = [&](std::size_t offset) {
        int line = 0;
        int column = 0;
        for (std::size_t index = 0; index < offset; ++index) {
            if (source[index] == '\n') {
                ++line;
                column = 0;
            } else {
                ++column;
            }
        }
        return TextEditor::Coordinates(line, column);
    };
    const TextEditor::Coordinates start = coordinateAt(match);
    const TextEditor::Coordinates end = coordinateAt(match + query.size());
    editor.SetSelection(start, end);
    editor.SetCursorPosition(end);
    return true;
}

bool GetLuaCompletionContext(TextEditor& editor, std::string& context,
    std::string& typed, int& replacementStart) {
    const TextEditor::Coordinates cursor = editor.GetCursorPosition();
    const std::string line = editor.GetCurrentLineText();
    const std::size_t column = std::min(
        static_cast<std::size_t>(std::max(0, cursor.mColumn)), line.size());
    std::size_t identifierStart = column;
    while (identifierStart > 0 && IsCodeIdentifierCharacter(line[identifierStart - 1])) {
        --identifierStart;
    }
    typed = line.substr(identifierStart, column - identifierStart);
    replacementStart = static_cast<int>(identifierStart);
    context.clear();
    if (identifierStart > 0 && line[identifierStart - 1] == '.') {
        std::size_t objectStart = identifierStart - 1;
        while (objectStart > 0 && IsCodeIdentifierCharacter(line[objectStart - 1])) {
            --objectStart;
        }
        context = line.substr(objectStart, identifierStart - objectStart);
        replacementStart = static_cast<int>(identifierStart);
    }
    return true;
}

// --- Lua auto-complete popup ------------------------------------------------
// Suggestions appear while typing. Up/Down choose, Tab accepts, Esc closes.
struct LuaAutoComplete {
    bool enabled = true;
    bool active = false;
    bool dismissed = false;
    int selected = 0;
    std::string context;       // "game." when completing after a dot, otherwise empty
    std::string typed;         // part of the word already typed
    std::string lastKey;       // context + typed of the previous frame
    std::string dismissedKey;  // context + typed when the popup was closed
    std::vector<std::string> items;
};

bool IsInsideLuaStringOrComment(const std::string& line, std::size_t column) {
    char quote = 0;
    for (std::size_t i = 0; i < column && i < line.size(); ++i) {
        const char c = line[i];
        if (quote != 0) {
            if (c == '\\') ++i;
            else if (c == quote) quote = 0;
        } else if (c == '"' || c == '\'') {
            quote = c;
        } else if (c == '-' && i + 1 < line.size() && line[i + 1] == '-') {
            return true;
        }
    }
    return quote != 0;
}

/// Rebuilds the suggestion list from the current caret position. Call before Render().
void UpdateLuaAutoComplete(LuaAutoComplete& state, TextEditor& widget, bool editorFocused) {
    state.active = false;
    state.items.clear();
    if (!state.enabled || !editorFocused || widget.HasSelection()) return;

    std::string context;
    std::string typed;
    int replacementStart = 0;
    GetLuaCompletionContext(widget, context, typed, replacementStart);

    const std::string line = widget.GetCurrentLineText();
    const TextEditor::Coordinates cursor = widget.GetCursorPosition();
    const std::size_t column = std::min(
        static_cast<std::size_t>(std::max(0, cursor.mColumn)), line.size());
    if (IsInsideLuaStringOrComment(line, column)) return;
    if (typed.empty() && context.empty()) {
        state.dismissed = false;
        return;
    }
    if (!typed.empty() && std::isdigit(static_cast<unsigned char>(typed[0])) != 0) return;

    const std::string key = context + typed;
    if (state.dismissed && key == state.dismissedKey) return;
    state.dismissed = false;

    std::vector<std::string> candidates = EditorUI::LuaCodeEditor::CompletionCandidates(context);
    if (context.empty()) {
        // Also offer words already used in the script (locals, function names).
        const std::string text = widget.GetText();
        for (std::size_t i = 0; i < text.size();) {
            if (!IsCodeIdentifierCharacter(text[i]) ||
                std::isdigit(static_cast<unsigned char>(text[i])) != 0) {
                ++i;
                continue;
            }
            const std::size_t wordStart = i;
            while (i < text.size() && IsCodeIdentifierCharacter(text[i])) ++i;
            if (i - wordStart >= 3) candidates.push_back(text.substr(wordStart, i - wordStart));
        }
        std::sort(candidates.begin(), candidates.end());
        candidates.erase(std::unique(candidates.begin(), candidates.end()), candidates.end());
    }

    for (const std::string& candidate : candidates) {
        if (candidate == typed) continue;
        if (candidate.rfind(typed, 0) == 0) state.items.push_back(candidate);
        if (state.items.size() >= 8) break;
    }
    if (state.items.empty()) return;

    if (key != state.lastKey) {
        state.selected = 0;
        state.lastKey = key;
    }
    state.selected = std::min(state.selected, static_cast<int>(state.items.size()) - 1);
    state.context = context;
    state.typed = typed;
    state.active = true;
}

void AcceptLuaAutoComplete(LuaAutoComplete& state, TextEditor& widget, const std::string& candidate) {
    const TextEditor::Coordinates cursor = widget.GetCursorPosition();
    if (!state.typed.empty()) {
        widget.SetSelection(
            TextEditor::Coordinates(cursor.mLine, cursor.mColumn - static_cast<int>(state.typed.size())),
            cursor);
        widget.Delete();
    }
    widget.InsertText(candidate);
    state.dismissed = true;
    state.dismissedKey = state.context + candidate;
    state.active = false;
}

/// Handles Up/Down/Tab/Esc while the popup is open. Returns true when a key was used,
/// in which case the editor must ignore keyboard input for this frame.
bool HandleLuaAutoCompleteKeys(LuaAutoComplete& state, TextEditor& widget) {
    if (!state.active || state.items.empty()) return false;
    const int count = static_cast<int>(state.items.size());
    if (ImGui::IsKeyPressed(ImGuiKey_DownArrow)) {
        state.selected = (state.selected + 1) % count;
        return true;
    }
    if (ImGui::IsKeyPressed(ImGuiKey_UpArrow)) {
        state.selected = (state.selected + count - 1) % count;
        return true;
    }
    if (ImGui::IsKeyPressed(ImGuiKey_Tab, false) && !ImGui::GetIO().KeyShift) {
        const std::string choice = state.items[static_cast<std::size_t>(state.selected)];
        AcceptLuaAutoComplete(state, widget, choice);
        return true;
    }
    if (ImGui::IsKeyPressed(ImGuiKey_Escape, false)) {
        state.dismissed = true;
        state.dismissedKey = state.context + state.typed;
        state.active = false;
        return true;
    }
    return false;
}

/// Draws the suggestion list over the bottom-left of the editor area. Call after Render().
void DrawLuaAutoComplete(const LuaAutoComplete& state, ImVec2 areaMin, ImVec2 areaMax) {
    if (!state.active || state.items.empty()) return;
    ImGui::SetNextWindowPos(
        ImVec2(areaMin.x + 12.0f, areaMax.y - 12.0f), ImGuiCond_Always, ImVec2(0.0f, 1.0f));
    ImGui::BeginTooltip();
    for (int i = 0; i < static_cast<int>(state.items.size()); ++i) {
        ImGui::Selectable(state.items[static_cast<std::size_t>(i)].c_str(), i == state.selected);
    }

    const std::string label = state.context + state.items[static_cast<std::size_t>(state.selected)];
    for (const EditorUI::LuaApiEntry& api : EditorUI::LuaCodeEditor::ApiReference()) {
        if (api.label != label) continue;
        ImGui::Separator();
        ImGui::PushTextWrapPos(ImGui::GetFontSize() * 28.0f);
        ImGui::TextUnformatted(api.signature.c_str());
        ImGui::TextDisabled("%s", api.description.c_str());
        ImGui::PopTextWrapPos();
        break;
    }
    ImGui::Separator();
    ImGui::TextDisabled("Up/Down choose   Tab accept   Esc close");
    ImGui::EndTooltip();
}

bool DrawVector3Control(const char* label, Vector3& value, float speed) {
    bool changed = false;
    ImGui::PushID(label);
    const float labelWidth = 64.0f;
    const float spacing = ImGui::GetStyle().ItemSpacing.x;
    // Each DragFloat draws its axis label to the right of the field, so that
    // label (text plus inner spacing) has to be reserved or the last axis is clipped.
    const float axisLabelWidth =
        ImGui::CalcTextSize("X").x + ImGui::GetStyle().ItemInnerSpacing.x;
    const float axisWidth = std::max(
        36.0f,
        (ImGui::GetContentRegionAvail().x - labelWidth - spacing * 2.0f -
            axisLabelWidth * 3.0f) / 3.0f);

    ImGui::AlignTextToFramePadding();
    ImGui::TextDisabled("%s", label);
    ImGui::SameLine(labelWidth);
    const char* axisNames[] = {"X", "Y", "Z"};
    const ImVec4 axisColors[] = {
        ImVec4(0.86f, 0.39f, 0.36f, 1.0f),
        ImVec4(0.48f, 0.72f, 0.48f, 1.0f),
        ImVec4(0.43f, 0.62f, 0.86f, 1.0f)
    };
    float* components[] = {&value.x, &value.y, &value.z};
    for (int axis = 0; axis < 3; ++axis) {
        ImGui::PushStyleColor(ImGuiCol_Text, axisColors[axis]);
        ImGui::SetNextItemWidth(axisWidth);
        ImGui::DragFloat(axisNames[axis], components[axis], speed, 0.0f, 0.0f, "%.2f");
        changed |= ImGui::IsItemEdited();
        ImGui::PopStyleColor();
        if (axis < 2) ImGui::SameLine();
    }
    ImGui::PopID();
    return changed;
}

bool DrawColorControl(const char* label, Color& color) {
    float value[] = {
        static_cast<float>(color.r) / 255.0f,
        static_cast<float>(color.g) / 255.0f,
        static_cast<float>(color.b) / 255.0f
    };
    if (!ImGui::ColorEdit3(label, value, ImGuiColorEditFlags_NoInputs)) return false;
    color.r = static_cast<unsigned char>(std::clamp(value[0], 0.0f, 1.0f) * 255.0f);
    color.g = static_cast<unsigned char>(std::clamp(value[1], 0.0f, 1.0f) * 255.0f);
    color.b = static_cast<unsigned char>(std::clamp(value[2], 0.0f, 1.0f) * 255.0f);
    return true;
}

bool IsScriptKeyDown(const std::string& name) {
    if (name == "W") return IsKeyDown(KEY_W);
    if (name == "A") return IsKeyDown(KEY_A);
    if (name == "S") return IsKeyDown(KEY_S);
    if (name == "D") return IsKeyDown(KEY_D);
    if (name == "SPACE") return IsKeyDown(KEY_SPACE);
    if (name == "SHIFT") return IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);
    if (name == "CTRL") return IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
    if (name == "UP") return IsKeyDown(KEY_UP);
    if (name == "DOWN") return IsKeyDown(KEY_DOWN);
    if (name == "LEFT") return IsKeyDown(KEY_LEFT);
    if (name == "RIGHT") return IsKeyDown(KEY_RIGHT);
    if (name == "ENTER") return IsKeyDown(KEY_ENTER);
    if (name == "ESCAPE") return IsKeyDown(KEY_ESCAPE);
    return false;
}

bool WasScriptKeyPressed(const std::string& name) {
    if (name == "W") return IsKeyPressed(KEY_W);
    if (name == "A") return IsKeyPressed(KEY_A);
    if (name == "S") return IsKeyPressed(KEY_S);
    if (name == "D") return IsKeyPressed(KEY_D);
    if (name == "SPACE") return IsKeyPressed(KEY_SPACE);
    if (name == "SHIFT") return IsKeyPressed(KEY_LEFT_SHIFT) || IsKeyPressed(KEY_RIGHT_SHIFT);
    if (name == "CTRL") return IsKeyPressed(KEY_LEFT_CONTROL) || IsKeyPressed(KEY_RIGHT_CONTROL);
    if (name == "UP") return IsKeyPressed(KEY_UP);
    if (name == "DOWN") return IsKeyPressed(KEY_DOWN);
    if (name == "LEFT") return IsKeyPressed(KEY_LEFT);
    if (name == "RIGHT") return IsKeyPressed(KEY_RIGHT);
    if (name == "ENTER") return IsKeyPressed(KEY_ENTER);
    if (name == "ESCAPE") return IsKeyPressed(KEY_ESCAPE);
    return false;
}

void OrbitCamera(Camera3D& camera, Vector2 mouseDelta) {
    Vector3 offset = Vector3Subtract(camera.position, camera.target);
    float distance = Vector3Length(offset);
    if (distance <= 0.001f) distance = 0.001f;

    float yaw = atan2f(offset.x, offset.z);
    float pitch = asinf(std::clamp(offset.y / distance, -0.999f, 0.999f));
    yaw -= mouseDelta.x * 0.005f;
    pitch += mouseDelta.y * 0.005f;
    pitch = std::clamp(pitch, -1.55f, 1.55f);

    float cosPitch = cosf(pitch);
    offset = {
        sinf(yaw) * cosPitch * distance,
        sinf(pitch) * distance,
        cosf(yaw) * cosPitch * distance
    };
    camera.position = Vector3Add(camera.target, offset);
}

void PanCamera(Camera3D& camera, Vector2 mouseDelta) {
    Vector3 forward = Vector3Normalize(Vector3Subtract(camera.target, camera.position));
    Vector3 right = Vector3Normalize(Vector3CrossProduct(forward, camera.up));
    Vector3 up = Vector3Normalize(Vector3CrossProduct(right, forward));
    float distance = Vector3Length(Vector3Subtract(camera.position, camera.target));
    float scale = std::max(0.001f, distance * 0.0020f);

    Vector3 movement = Vector3Add(
        Vector3Scale(right, -mouseDelta.x * scale),
        Vector3Scale(up, mouseDelta.y * scale));
    camera.position = Vector3Add(camera.position, movement);
    camera.target = Vector3Add(camera.target, movement);
}

void ZoomCamera(Camera3D& camera, float wheel) {
    if (std::fabs(wheel) < 0.001f) return;
    Vector3 forward = Vector3Normalize(Vector3Subtract(camera.target, camera.position));
    float distance = Vector3Length(Vector3Subtract(camera.position, camera.target));
    float scale = std::clamp(distance * 0.12f, 0.15f, 3.0f);
    distance = std::clamp(distance - wheel * scale, 0.5f, 500.0f);
    camera.position = Vector3Add(camera.target, Vector3Scale(forward, -distance));
}

void DrawSceneObject(const GameObject& object, bool selected, bool wireframe) {
    const Vector3 position = object.transform.position;
    const Vector3 rotation = object.transform.rotation;
    const Vector3 scale = object.transform.scale;

    rlPushMatrix();
    rlTranslatef(position.x, position.y, position.z);
    rlRotatef(rotation.y, 0.0f, 1.0f, 0.0f);
    rlRotatef(rotation.x, 1.0f, 0.0f, 0.0f);
    rlRotatef(rotation.z, 0.0f, 0.0f, 1.0f);
    rlScalef(scale.x, scale.y, scale.z);

    if (object.hasMeshRenderer && object.meshRenderer.enabled) {
        const Color color = selected ? Color{235, 174, 99, 255} : object.meshRenderer.tint;
        const Color outline = selected ? Color{255, 215, 150, 255} : Color{43, 52, 65, 255};
        switch (object.type) {
        case ObjectType::Cube:
            if (!wireframe) DrawCube({0.0f, 0.0f, 0.0f}, 1.0f, 1.0f, 1.0f, color);
            DrawCubeWires({0.0f, 0.0f, 0.0f}, 1.0f, 1.0f, 1.0f, outline);
            break;
        case ObjectType::Sphere:
            if (!wireframe) DrawSphere({0.0f, 0.0f, 0.0f}, 0.5f, color);
            DrawSphereWires({0.0f, 0.0f, 0.0f}, 0.5f, 12, 12, outline);
            break;
        case ObjectType::Plane:
            if (!wireframe) DrawPlane({0.0f, 0.0f, 0.0f}, {1.0f, 1.0f}, color);
            DrawLine3D({-0.5f, 0.0f, -0.5f}, {0.5f, 0.0f, -0.5f}, outline);
            DrawLine3D({0.5f, 0.0f, -0.5f}, {0.5f, 0.0f, 0.5f}, outline);
            DrawLine3D({0.5f, 0.0f, 0.5f}, {-0.5f, 0.0f, 0.5f}, outline);
            DrawLine3D({-0.5f, 0.0f, 0.5f}, {-0.5f, 0.0f, -0.5f}, outline);
            break;
        case ObjectType::Empty:
            break;
        }
    }

    if (object.type == ObjectType::Empty) {
        DrawSphereWires({0.0f, 0.0f, 0.0f}, 0.15f, 8, 8, selected ? YELLOW : LIGHTGRAY);
        DrawLine3D({-0.25f, 0.0f, 0.0f}, {0.25f, 0.0f, 0.0f}, RED);
        DrawLine3D({0.0f, -0.25f, 0.0f}, {0.0f, 0.25f, 0.0f}, GREEN);
        DrawLine3D({0.0f, 0.0f, -0.25f}, {0.0f, 0.0f, 0.25f}, BLUE);
    }

    if (selected && object.hasCollider && object.collider.enabled) {
        const Vector3 center = object.collider.center;
        const Color colliderColor = object.collider.isTrigger ?
            Color{218, 172, 92, 190} : Color{93, 204, 157, 210};
        if (object.collider.shape == ColliderShape::Box) {
            DrawCubeWires(center, object.collider.size.x, object.collider.size.y,
                object.collider.size.z, colliderColor);
        } else if (object.collider.shape == ColliderShape::Sphere) {
            DrawSphereWires(center, object.collider.radius, 12, 12, colliderColor);
        } else {
            const float halfCylinder = std::max(
                0.0f, object.collider.height * 0.5f - object.collider.radius);
            DrawCylinderWires(center, object.collider.radius, object.collider.radius,
                std::max(0.0f, object.collider.height - object.collider.radius * 2.0f),
                12, colliderColor);
            DrawSphereWires({center.x, center.y - halfCylinder, center.z},
                object.collider.radius, 12, 12, colliderColor);
            DrawSphereWires({center.x, center.y + halfCylinder, center.z},
                object.collider.radius, 12, 12, colliderColor);
        }
    }

    if (selected && object.hasLight && object.light.enabled) {
        const Color lightColor = object.light.color;
        DrawSphereWires({0.0f, 0.0f, 0.0f}, 0.18f, 8, 8, lightColor);
        if (object.light.type != LightType::Directional) {
            DrawCircle3D({0.0f, 0.0f, 0.0f}, object.light.range,
                {1, 0, 0}, 90.0f, Fade(lightColor, 0.35f));
            DrawCircle3D({0.0f, 0.0f, 0.0f}, object.light.range,
                {0, 1, 0}, 90.0f, Fade(lightColor, 0.35f));
            DrawCircle3D({0.0f, 0.0f, 0.0f}, object.light.range,
                {0, 0, 1}, 90.0f, Fade(lightColor, 0.35f));
        }
    }

    rlPopMatrix();
}

}

Application::Application() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(1280, 720, "GameEngine Editor");
    SetTargetFPS(60);

    rlImGuiBeginInitImGui();
    ImGui::StyleColorsDark();
    ImGuiIO& io = ImGui::GetIO();
    io.Fonts->Clear();
    const std::filesystem::path gameFontPath =
        FindProjectFontFolder("ge_font");
    if (!gameFontPath.empty()) {
        io.FontDefault = io.Fonts->AddFontFromFileTTF(
            gameFontPath.string().c_str(), 15.0f);
    }
    if (io.FontDefault == nullptr) {
        const char* uiFontPath = "C:\\Windows\\Fonts\\segoeui.ttf";
        if (std::filesystem::exists(uiFontPath)) {
            io.FontDefault = io.Fonts->AddFontFromFileTTF(uiFontPath, 15.0f);
        }
    }

    if (io.FontDefault != nullptr) MergeSymbolFallback(io, 15.0f);

    const std::filesystem::path editorFontPath =
        FindProjectFontFolder("ed_font");
    if (!editorFontPath.empty()) {
        m_codeFont = io.Fonts->AddFontFromFileTTF(
            editorFontPath.string().c_str(), 15.0f);
    }
    if (m_codeFont == nullptr) {
        const char* codeFontPath = "Assets/Fonts/JetBrainsMono-Regular.ttf";
        if (std::filesystem::exists(codeFontPath)) {
            m_codeFont = io.Fonts->AddFontFromFileTTF(codeFontPath, 15.0f);
        }
    }
    if (m_codeFont == nullptr) {
        const char* fallbackCodeFontPath = "C:\\Windows\\Fonts\\consola.ttf";
        if (std::filesystem::exists(fallbackCodeFontPath)) {
            m_codeFont = io.Fonts->AddFontFromFileTTF(fallbackCodeFontPath, 15.0f);
        }
    }
    if (io.FontDefault == nullptr) {
        io.FontDefault = io.Fonts->AddFontFromFileTTF(
            "Assets/Fonts/JetBrainsMono-Regular.ttf", 14.0f);
        if (io.FontDefault != nullptr) MergeSymbolFallback(io, 14.0f);
    }
    io.ConfigWindowsMoveFromTitleBarOnly = true;
    io.FontGlobalScale = 1.0f;
    rlImGuiEndInitImGui();
    LoadIcons();
    ConfigureEditorStyle();

    GameObject& cube = m_scene.CreateObject(ObjectType::Cube, "Cube");
    cube.transform.position.y = 0.5f;
    m_selectedObjectId = cube.id;
}

Application::~Application() {
    UnloadIcons();
    rlImGuiShutdown();
    CloseWindow();
}

void Application::Run() {
    // --- Editor frame state ------------------------------------------------
    // Most editor-only state remains local to Run so its lifetime and frame
    // ownership are clear. Scene data remains in m_scene.
    Camera3D camera{};
    camera.position = {8.0f, 6.0f, 8.0f};
    camera.target = {0.0f, 0.0f, 0.0f};
    camera.up = {0.0f, 1.0f, 0.0f};
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    RenderTexture2D viewportTexture = LoadRenderTexture(1280, 720);
    bool wireframe = false;
    bool showGrid = true;
    bool showGizmos = true;
    bool orthographicView = false;
    bool selectMode = false;
    bool gridSnapping = false;
    bool rotationSnapping = false;
    GizmoMode gizmoMode = GizmoMode::Translate;
    int activeGizmoAxis = -1;
    Vector2 previousGizmoMouse{};
    bool trackingRightClick = false;
    bool rightClickDragged = false;
    Vector2 rightClickMotion{};
    Vector2 rightClickStart{};
    bool openObjectContext = false;
    Vector2 objectContextPosition{};
    std::uint64_t contextObjectId = 0;
    std::uint64_t rightClickObjectId = 0;
    std::uint64_t pendingHierarchyDuplicateId = 0;
    std::uint64_t pendingHierarchyDeleteId = 0;
    std::uint64_t pendingRenameObjectId = 0;
    char pendingRenameObjectName[128] = {};
    std::filesystem::path pendingRenameScriptPath;
    char pendingRenameScriptName[128] = {};
    int centerWorkspaceTab = 0;
    float luaEditorFontSize = 15.0f;
    bool sceneDirty = false;
    bool editSceneWasDirty = false;
    bool isPlaying = false;
    bool isPaused = false;
    Scene editSceneBackup;
    std::unique_ptr<ScriptRuntime> scriptRuntime;
    EditorUI::LuaScriptWorkspace scriptWorkspace;
    bool scriptEditorOpen = false;
    bool pendingScriptEditorOpen = false;
    char saveScriptAsPath[512] = "Scripts/NewScript.lua";
    char scriptFindText[128] = {};
    char scriptReplaceText[128] = {};
    char scriptExplorerSearch[128] = {};
    bool showCompletions = false;
    LuaAutoComplete luaAutoComplete;
    bool showApiReference = true;
    std::string scriptDiagnostic;
    int scriptDiagnosticLine = 0;
    int pendingScriptCloseIndex = -1;
    EditorUI::EditorPreferences editorPreferences;
    std::string preferencesError;
    const bool preferencesLoaded = EditorUI::LoadPreferences(editorPreferences, preferencesError);
    auto& themeSettings = editorPreferences.theme;
    auto& layoutSettings = editorPreferences.layout;
    float& outlinerWidth = layoutSettings.outlinerWidth;
    float& inspectorWidth = layoutSettings.inspectorWidth;
    float& bottomHeight = layoutSettings.bottomHeight;
    float& assetTileSize = layoutSettings.assetTileSize;
    bool& showOutliner = layoutSettings.showOutliner;
    bool& showInspector = layoutSettings.showInspector;
    bool& showBottomPanel = layoutSettings.showBottomPanel;
    bool& assetGridView = layoutSettings.assetGridView;
    int& bottomTab = layoutSettings.bottomTab;
    std::string status = preferencesLoaded ? "Ready" : "Preferences load failed: " + preferencesError;
    enum class PendingAction { None, NewScene, OpenScene };
    PendingAction pendingAction = PendingAction::None;
    std::string pendingScenePath;
    char openPath[512] = {};
    char saveAsPath[512] = {};
    const std::filesystem::path projectRoot = std::filesystem::current_path();
    std::filesystem::path browserDirectory = projectRoot;
    std::vector<std::filesystem::directory_entry> browserEntries;
    std::vector<std::filesystem::path> browserHistory{projectRoot};
    std::size_t browserHistoryIndex = 0;
    std::filesystem::path selectedBrowserEntry;
    char browserSearch[128] = {};
    char hierarchySearch[128] = {};
    char newFolderName[128] = {};
    char importPath[512] = {};
    bool refreshBrowser = true;
    bool exitRequested = false;
    char logSearch[128] = {};
    std::vector<std::string> editorLogs{"Editor session started."};
    if (!preferencesLoaded) editorLogs.push_back(status);
    std::string lastLoggedStatus = status;
    EditorUI::ApplyTheme(themeSettings);
    EditorUI::EditorPreferences lastSavedPreferences = editorPreferences;
    EditorUI::EditorPreferences lastObservedPreferences = editorPreferences;
    bool preferencesDirty = false;
    double preferencesChangedAt = 0.0;
    double lastPreferencesSaveAttempt = 0.0;
    const auto resetLayout = [&]() {
        outlinerWidth = 255.0f;
        inspectorWidth = 310.0f;
        bottomHeight = 230.0f;
        showOutliner = true;
        showInspector = true;
        showBottomPanel = true;
        assetGridView = true;
        assetTileSize = 100.0f;
        bottomTab = 0;
        status = "Workspace layout reset";
    };
    const auto saveEditorPreferences = [&](bool reportSuccess) {
        std::string error;
        if (!EditorUI::SavePreferences(editorPreferences, error)) {
            status = "Preferences save failed: " + error;
            lastPreferencesSaveAttempt = GetTime();
            return false;
        }
        lastSavedPreferences = editorPreferences;
        preferencesDirty = false;
        lastPreferencesSaveAttempt = GetTime();
        if (reportSuccess) status = "Editor layout and theme saved";
        return true;
    };
    std::snprintf(openPath, sizeof(openPath), "%s", DefaultScenePath);
    std::snprintf(saveAsPath, sizeof(saveAsPath), "%s", DefaultScenePath);

    const auto saveScene = [&](const std::string& path) {
        std::string error;
        if (SceneSerializer::Save(m_scene, path, error)) {
            m_sceneFilePath = path;
            sceneDirty = false;
            status = "Saved scene to " + path;
        } else {
            status = "Save failed: " + error;
        }
    };

    const auto openScene = [&](const std::string& path) {
        Scene loadedScene;
        std::string error;
        if (!SceneSerializer::Load(path, loadedScene, error)) {
            status = "Open failed: " + error;
            return;
        }
        m_scene = std::move(loadedScene);
        m_sceneFilePath = path;
        m_selectedObjectId = m_scene.GetObjects().empty() ? 0 : m_scene.GetObjects().front().id;
        sceneDirty = false;
        status = "Opened scene from " + path;
    };

    const auto createNewScene = [&]() {
        m_scene = Scene("Untitled");
        m_sceneFilePath.clear();
        m_selectedObjectId = 0;
        sceneDirty = false;
        status = "Created a new empty scene";
    };

    const auto resolveScriptPath = [&](const std::string& pathText) {
        std::filesystem::path path(pathText);
        if (path.is_relative()) path = projectRoot / path;
        std::error_code error;
        const std::filesystem::path normalized = std::filesystem::weakly_canonical(path, error);
        return error ? path.lexically_normal() : normalized;
    };

    const auto openLuaScriptTab = [&](const std::filesystem::path& path) {
        (void)path;
        centerWorkspaceTab = 1;
        scriptEditorOpen = true;
        pendingScriptEditorOpen = true;
        status = "Opened Lua Script Editor";
        return true;
    };

    const auto openScriptFile = [&](const std::filesystem::path& path) {
        std::string error;
        if (path.extension() != ".lua") {
            status = "Only .lua files can be opened in the Lua editor.";
            return false;
        }
        if (scriptWorkspace.OpenFile(path, error) == nullptr) {
            status = "Script open failed: " + error;
            return false;
        }
        scriptDiagnostic.clear();
        scriptDiagnosticLine = 0;
        openLuaScriptTab(path);
        pendingScriptEditorOpen = false;
        scriptEditorOpen = true;
        centerWorkspaceTab = 1;
        status = "Opened script " + path.filename().string();
        return true;
    };

    const auto openSceneScript = [&](GameObject& object) {
        if (!object.hasScript) {
            object.hasScript = true;
            sceneDirty = true;
        }
        if (!object.script.sourcePath.empty()) {
            const auto path = resolveScriptPath(object.script.sourcePath);
            if (std::filesystem::exists(path) && openScriptFile(path)) {
                EditorUI::LuaScriptDocument* document = scriptWorkspace.Active();
                document->objectId = object.id;
            } else {
                std::filesystem::create_directories(projectRoot / "Scripts");
                const std::filesystem::path path =
                    projectRoot / "Scripts" / (object.name + ".lua");
                std::ofstream output(path, std::ios::binary | std::ios::trunc);
                if (output) output.write(object.script.source.data(),
                    static_cast<std::streamsize>(object.script.source.size()));
                object.script.sourcePath =
                    (std::filesystem::path("Scripts") / path.filename()).string();
                sceneDirty = true;
                openLuaScriptTab(path);
            }
        } else {
            std::filesystem::create_directories(projectRoot / "Scripts");
            std::filesystem::path path =
                projectRoot / "Scripts" / (object.name + ".lua");
            std::ofstream output(path, std::ios::binary | std::ios::trunc);
            if (output) output.write(object.script.source.data(),
                static_cast<std::streamsize>(object.script.source.size()));
            object.script.sourcePath =
                (std::filesystem::path("Scripts") / path.filename()).string();
            sceneDirty = true;
            openLuaScriptTab(path);
        }
        scriptDiagnostic.clear();
        scriptDiagnosticLine = 0;
    };

    const auto syncScriptDocument = [&](EditorUI::LuaScriptDocument& document) {
        const std::string source = document.editor->Widget().GetText();
        std::vector<std::uint64_t> objectIds;
        if (document.objectId != 0) objectIds.push_back(document.objectId);
        if (!document.filePath.empty()) {
            for (const GameObject& object : m_scene.GetObjects()) {
                if (!object.hasScript || object.script.sourcePath.empty()) continue;
                if (resolveScriptPath(object.script.sourcePath) == document.filePath &&
                    std::find(objectIds.begin(), objectIds.end(), object.id) == objectIds.end()) {
                    objectIds.push_back(object.id);
                }
            }
        }
        for (const std::uint64_t objectId : objectIds) {
            GameObject* object = m_scene.FindObject(objectId);
            if (object == nullptr || !object->hasScript) continue;
            object->script.source = source;
            if (!document.filePath.empty()) {
                const auto relative = document.filePath.lexically_relative(projectRoot);
                const bool insideProject = !relative.empty() &&
                    (relative.begin() == relative.end() || *relative.begin() != "..");
                object->script.sourcePath =
                    insideProject ? relative.string() : document.filePath.string();
            }
            sceneDirty = true;
        }
    };

    const auto saveScriptDocument = [&](EditorUI::LuaScriptDocument& document, bool saveAs) {
        const std::string source = document.editor->Widget().GetText();
        std::string error;
        const bool saved = saveAs
            ? scriptWorkspace.SaveDocumentAs(document, saveScriptAsPath, error)
            : document.filePath.empty()
                ? (document.savedText = source, true)
                : scriptWorkspace.SaveDocument(document, error);
        if (!saved) {
            status = "Script save failed: " + error;
            return false;
        }
        syncScriptDocument(document);
        scriptWorkspace.MarkSaved(document);
        status = document.filePath.empty()
            ? "Applied script source to the scene; save the scene to keep it"
            : "Saved Lua script " + document.filePath.filename().string();
        return true;
    };

    const auto validateScriptDocument = [&](EditorUI::LuaScriptDocument& document) {
        std::string error;
        const std::string chunkName = document.filePath.empty()
            ? document.title : document.filePath.string();
        const bool valid = ScriptRuntime::ValidateSource(
            document.editor->Widget().GetText(), chunkName, error);
        scriptDiagnostic = valid ? "Syntax is valid." : error;
        scriptDiagnosticLine = 0;
        if (!valid) {
            std::smatch match;
            if (std::regex_search(error, match, std::regex(":(\\d+):")) && match.size() > 1) {
                scriptDiagnosticLine = std::stoi(match[1].str());
            }
            editorLogs.push_back("[Lua syntax] " + error);
            if (editorLogs.size() > 500) editorLogs.erase(editorLogs.begin());
        }
        return valid;
    };

    const auto createLuaScript = [&](std::uint64_t targetObjectId,
                                      const std::filesystem::path& targetDirectory) {
        std::error_code directoryError;
        const std::filesystem::path scriptsDirectory =
            targetDirectory.empty() ? projectRoot / "Scripts" : targetDirectory;
        std::filesystem::create_directories(scriptsDirectory, directoryError);
        if (directoryError) {
            status = "Could not create Scripts folder: " + directoryError.message();
            return;
        }
        std::filesystem::path path;
        std::error_code existsError;
        for (int suffix = 0;; ++suffix) {
            const std::string fileName = suffix == 0 ? "NewScript.lua" :
                "NewScript" + std::to_string(suffix) + ".lua";
            path = scriptsDirectory / fileName;
            if (!std::filesystem::exists(path, existsError)) break;
            if (existsError) {
                status = "Could not check script path: " + existsError.message();
                return;
            }
        }
        std::string error;
        const std::string templateSource =
            "function start()\n"
            "    print(\"Script started\")\n"
            "end\n\n"
            "function update(dt)\n"
            "    -- Runs once per frame while the scene is playing.\n"
            "end\n";
        EditorUI::LuaScriptDocument* document =
            scriptWorkspace.CreateFile(path, templateSource, error);
        if (document == nullptr) {
            status = "Could not create Lua script: " + error;
            return;
        }
        GameObject* selectedObject = m_scene.FindObject(
            targetObjectId != 0 ? targetObjectId : m_selectedObjectId);
        if (targetObjectId == 0 && !targetDirectory.empty()) selectedObject = nullptr;
        if (selectedObject != nullptr) {
            selectedObject->hasScript = true;
            selectedObject->script.enabled = true;
            const auto relative = path.lexically_relative(projectRoot);
            selectedObject->script.sourcePath =
                !relative.empty() &&
                (relative.begin() == relative.end() || *relative.begin() != "..")
                    ? relative.string() : path.string();
            selectedObject->script.source = templateSource;
            document->objectId = selectedObject->id;
            sceneDirty = true;
            status = "Created and attached " + path.filename().string();
        } else {
            status = "Created " + path.filename().string();
        }
        openLuaScriptTab(path);
    };

    const auto performPendingAction = [&]() {
        if (pendingAction == PendingAction::NewScene) {
            createNewScene();
        } else if (pendingAction == PendingAction::OpenScene) {
            openScene(pendingScenePath);
        }
        pendingAction = PendingAction::None;
        pendingScenePath.clear();
    };

    const auto startPlayMode = [&]() {
        editSceneBackup = m_scene;
        editSceneWasDirty = sceneDirty;
        scriptRuntime = std::make_unique<ScriptRuntime>(
            m_scene, IsScriptKeyDown, WasScriptKeyPressed,
            [&editorLogs](const std::string& message) {
                editorLogs.push_back("[Lua] " + message);
                if (editorLogs.size() > 500) editorLogs.erase(editorLogs.begin());
            });
        std::string error;
        if (!scriptRuntime->Start(error)) {
            scriptRuntime.reset();
            m_scene = std::move(editSceneBackup);
            status = "Script start failed: " + error;
            return;
        }
        isPlaying = true;
        isPaused = false;
        sceneDirty = editSceneWasDirty;
        status = "Play mode started";
    };

    const auto stopPlayMode = [&]() {
        if (!isPlaying) return;
        if (scriptRuntime) scriptRuntime->Stop();
        scriptRuntime.reset();
        m_scene = std::move(editSceneBackup);
        isPlaying = false;
        isPaused = false;
        sceneDirty = editSceneWasDirty;
        status = "Play mode stopped; editor scene restored";
    };

    const auto navigateBrowserTo = [&](const std::filesystem::path& destination, bool addHistory) {
        std::error_code error;
        const std::filesystem::path normalized = std::filesystem::weakly_canonical(destination, error);
        if (error || !std::filesystem::is_directory(normalized, error) || error) {
            status = "Could not open folder: " + destination.string();
            return;
        }

        const std::filesystem::path relative = normalized.lexically_relative(projectRoot);
        if (relative.empty() && normalized != projectRoot) {
            status = "Folders outside this project are not available in the project browser.";
            return;
        }
        for (const auto& component : relative) {
            if (component == "..") {
                status = "Folders outside this project are not available in the project browser.";
                return;
            }
        }

        browserDirectory = normalized;
        selectedBrowserEntry.clear();
        refreshBrowser = true;
        if (addHistory) {
            browserHistory.resize(browserHistoryIndex + 1);
            if (browserHistory.empty() || browserHistory.back() != normalized) {
                browserHistory.push_back(normalized);
                browserHistoryIndex = browserHistory.size() - 1;
            }
        }
    };

    while (!WindowShouldClose() && !exitRequested) {
        // --- Per-frame runtime update --------------------------------------
        if (!scriptEditorOpen && !isPlaying &&
            IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_S)) {
            saveScene(m_sceneFilePath.empty() ? DefaultScenePath : m_sceneFilePath);
        }

        if (isPlaying && !isPaused && scriptRuntime) {
            std::string scriptError;
            if (!scriptRuntime->Update(std::min(GetFrameTime(), 0.1f), scriptError)) {
                isPaused = true;
                status = "Script runtime error: " + scriptError;
            }
        }
        if (status != lastLoggedStatus) {
            editorLogs.push_back(status);
            if (editorLogs.size() > 500) editorLogs.erase(editorLogs.begin());
            lastLoggedStatus = status;
        }

        BeginDrawing();
        // --- Premium Dark Background with Subtle Grid ---

        // Draw main background with a soft 1px grid pattern for depth
        ClearBackground(Color{unsigned char(kMainBackground[0] * 255),
            unsigned char(kMainBackground[1] * 255),
            unsigned char(kMainBackground[2] * 255), 255});

        // Optional: subtle grid overlay (comment out if performance is concern)
        // ImGui::GetBackgroundDrawList()->AddRect(mainViewport->WorkPos, mainViewport->WorkPos + mainViewport->WorkSize, Color{kBorder[0]*255, kBorder[1]*255, kBorder[2]*255, 255}, 1.0f);

        // --- ImGui host and menu bar ---------------------------------------
        rlImGuiBegin();

        ImGuiViewport* mainViewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(mainViewport->WorkPos);
        ImGui::SetNextWindowSize(mainViewport->WorkSize);
        const ImGuiWindowFlags hostFlags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse |
            ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoScrollbar |
            ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_MenuBar;
        ImGui::Begin("GameEngine", nullptr, hostFlags);

            // --- Premium Main Menu Bar with Glass Effect ---

            // Menu bar background with subtle glass effect
            ImGui::GetWindowDrawList()->AddRectFilled(
                ImGui::GetCursorScreenPos(),
                ImVec2(ImGui::GetWindowWidth(), ImGui::GetCursorPos().y + 44.0f),
                kSecondaryBackground,
                0.0f);
            ImGui::SetCursorPosY(6.0f);

            // --- File Menu ---

            ImGui::PushStyleColor(ImGuiCol_Menu, kMatteBlack);
            ImGui::PushStyleColor(ImGuiCol_MenuBarBg, kMatteBlack);
            ImGui::PushStyleColor(ImGuiCol_PopupBg, kSecondaryBackground);
            ImGui::PushStyleColor(ImGuiCol_MenuHovered, kSecondaryBackground);
            ImGui::PushStyleColor(ImGuiCol_MenuRounded, 0.0f);
            if (ImGui::BeginMenu("File")) {
                ImGui::PushStyleColor(ImGuiCol_MenuItemBg, kPanelBackground);
                ImGui::PushStyleColor(ImGuiCol_MenuItemBgHovered, kSecondaryBackground);
                ImGui::PushStyleColor(ImGuiCol_MenuItemBgActive, kElectricBlue);
                ImGui::PushStyleColor(ImGuiCol_Text, kPrimaryText);

                // File actions
                if (ImGui::MenuItem("New Scene")) {
                    if (sceneDirty) {
                        pendingAction = PendingAction::NewScene;
                        pendingScenePath.clear();
                        ImGui::OpenPopup("Unsaved Changes");
                    } else {
                        createNewScene();
                    }
                }

                if (ImGui::MenuItem("Open Scene...", "Ctrl+O")) {
                    std::snprintf(openPath, sizeof(openPath), "%s",
                        m_sceneFilePath.empty() ? DefaultScenePath : m_sceneFilePath.c_str());
                    ImGui::OpenPopup("Open Scene");
                }

                if (ImGui::MenuItem("Save Scene", "Ctrl+S")) {
                    saveScene(m_sceneFilePath.empty() ? DefaultScenePath : m_sceneFilePath);
                }

                if (ImGui::MenuItem("Save Scene As...", "Ctrl+Shift+S")) {
                    std::snprintf(saveAsPath, sizeof(saveAsPath), "%s",
                        m_sceneFilePath.empty() ? DefaultScenePath : m_sceneFilePath.c_str());
                    ImGui::OpenPopup("Save Scene As");
                }

                ImGui::Separator();

                // Project submenu
                if (ImGui::BeginMenu("Project")) {
                    if (ImGui::MenuItem("New Project...")) {
                        status = "New project not yet implemented";
                    }
                    if (ImGui::MenuItem("Open Project...")) {
                        status = "Open project not yet implemented";
                    }
                    ImGui::Separator();
                    ImGui::MenuItem("Recent Projects");
                    if (ImGui::BeginMenu("")) {}
                    ImGui::EndMenu();
                    ImGui::Separator();
                    if (ImGui::MenuItem("Project Settings...")) {
                        status = "Project settings not yet implemented";
                    }
                }
                ImGui::EndMenu();
                ImGui::PopStyleColor(7);
            }
            else
                ImGui::PopStyleColor(7);

            // --- Edit Menu ---

            if (ImGui::BeginMenu("Edit")) {
                ImGui::PushStyleColor(ImGuiCol_MenuItemBg, kPanelBackground);
                ImGui::PushStyleColor(ImGuiCol_MenuItemBgHovered, kSecondaryBackground);
                ImGui::PushStyleColor(ImGuiCol_MenuItemBgActive, kElectricBlue);
                ImGui::PushStyleColor(ImGuiCol_Text, kPrimaryText);

                ImGui::MenuItem("Undo", "Ctrl+Z", nullptr, false);
                ImGui::MenuItem("Redo", "Ctrl+Y", nullptr, false);
                ImGui::Separator();
                if (ImGui::MenuItem("Cut", "Ctrl+X", nullptr, false)) {
                    status = "Cut not yet implemented";
                }
                if (ImGui::MenuItem("Copy", "Ctrl+C", nullptr, false)) {
                    status = "Copy not yet implemented";
                }
                if (ImGui::MenuItem("Paste", "Ctrl+V", nullptr, false)) {
                    status = "Paste not yet implemented";
                }
                ImGui::Separator();
                if (ImGui::MenuItem("Delete", "Del", nullptr, false)) {
                    status = "Delete not yet implemented";
                }
                if (ImGui::MenuItem("Select All", "Ctrl+A", nullptr, false)) {
                    status = "Select All not yet implemented";
                }

                ImGui::PopStyleColor(4);
                ImGui::EndMenu();
            }

            // --- View Menu ---

            if (ImGui::BeginMenu("View")) {
                ImGui::PushStyleColor(ImGuiCol_MenuItemBg, kPanelBackground);
                ImGui::PushStyleColor(ImGuiCol_MenuItemBgHovered, kSecondaryBackground);
                ImGui::PushStyleColor(ImGuiCol_MenuItemBgActive, kElectricBlue);
                ImGui::PushStyleColor(ImGuiCol_Text, kPrimaryText);

                ImGui::MenuItem("World Outliner", nullptr, &showOutliner);
                ImGui::MenuItem("Inspector", nullptr, &showInspector);
                if (ImGui::MenuItem("Content Browser")) {
                    showBottomPanel = true;
                    bottomTab = 0;
                }
                if (ImGui::MenuItem("Console")) {
                    showBottomPanel = true;
                    bottomTab = 1;
                }
                if (ImGui::MenuItem("Output Log")) {
                    showBottomPanel = true;
                    bottomTab = 2;
                }
                if (ImGui::MenuItem("Profiler")) {}
                ImGui::Separator();
                ImGui::MenuItem("Viewport Settings");

                ImGui::PopStyleColor(4);
                ImGui::EndMenu();
            }

            // --- Tools Menu ---

            if (ImGui::BeginMenu("Tools")) {
                ImGui::PushStyleColor(ImGuiCol_MenuItemBg, kPanelBackground);
                ImGui::PushStyleColor(ImGuiCol_MenuItemBgHovered, kSecondaryBackground);
                ImGui::PushStyleColor(ImGuiCol_MenuItemBgActive, kElectricBlue);
                ImGui::PushStyleColor(ImGuiCol_Text, kPrimaryText);

                if (ImGui::MenuItem("Place Actors")) {}
                if (ImGui::MenuItem("Blueprint Editor")) {}
                if (ImGui::MenuItem("Build Settings")) {}

                ImGui::PopStyleColor(4);
                ImGui::EndMenu();
            }

            // --- Help Menu ---

            if (ImGui::BeginMenu("Help")) {
                ImGui::PushStyleColor(ImGuiCol_MenuItemBg, kPanelBackground);
                ImGui::PushStyleColor(ImGuiCol_MenuItemBgHovered, kSecondaryBackground);
                ImGui::PushStyleColor(ImGuiCol_MenuItemBgActive, kElectricBlue);
                ImGui::PushStyleColor(ImGuiCol_Text, kPrimaryText);

                if (ImGui::MenuItem("Contents")) {}
                if (ImGui::MenuItem("About")) {
                    ImGui::SetTooltip("Game Engine Editor v1.0");
                }

                ImGui::PopStyleColor(4);
                ImGui::EndMenu();
            }

            ImGui::EndMenuBar();
        }

        if (ImGui::BeginPopupModal("Open Scene", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextWrapped("Enter a scene file path relative to the project folder or an absolute path.");
            ImGui::InputText("Scene file", openPath, IM_ARRAYSIZE(openPath));
            if (ImGui::Button("Open", ImVec2(120, 0))) {
                const std::string path = openPath;
                if (sceneDirty) {
                    pendingAction = PendingAction::OpenScene;
                    pendingScenePath = path;
                    ImGui::CloseCurrentPopup();
                    ImGui::OpenPopup("Unsaved Changes");
                } else {
                    openScene(path);
                    if (status.rfind("Opened scene", 0) == 0) ImGui::CloseCurrentPopup();
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Cancel", ImVec2(120, 0))) ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
        }
        if (ImGui::BeginPopupModal("Unsaved Changes", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextWrapped("This scene has unsaved changes. Save them before continuing?");
            if (ImGui::Button("Save", ImVec2(100, 0))) {
                saveScene(m_sceneFilePath.empty() ? DefaultScenePath : m_sceneFilePath);
                if (!sceneDirty) {
                    performPendingAction();
                    ImGui::CloseCurrentPopup();
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Discard", ImVec2(100, 0))) {
                performPendingAction();
                ImGui::CloseCurrentPopup();
            }
            ImGui::SameLine();
            if (ImGui::Button("Cancel", ImVec2(100, 0))) {
                pendingAction = PendingAction::None;
                pendingScenePath.clear();
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }
        if (ImGui::BeginPopupModal("Save Scene As", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextWrapped("Scene files use the JSON format and are saved relative to the project folder.");
            ImGui::InputText("Scene file", saveAsPath, IM_ARRAYSIZE(saveAsPath));
            if (ImGui::Button("Save", ImVec2(120, 0))) {
                saveScene(saveAsPath);
                if (status.rfind("Saved scene", 0) == 0) ImGui::CloseCurrentPopup();
            }
            ImGui::SameLine();
            if (ImGui::Button("Cancel", ImVec2(120, 0))) ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
        }
        if (ImGui::BeginPopupModal("Rename Object", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextWrapped("Enter a new name for this object.");
            ImGui::SetNextItemWidth(260.0f);
            ImGui::InputText("Name", pendingRenameObjectName, IM_ARRAYSIZE(pendingRenameObjectName));
            if (ImGui::Button("Rename", ImVec2(100.0f, 0.0f))) {
                const std::string newName = pendingRenameObjectName;
                if (!newName.empty()) {
                    if (GameObject* object = m_scene.FindObject(pendingRenameObjectId)) {
                        object->name = newName;
                        sceneDirty = true;
                        status = "Renamed object";
                    }
                    pendingRenameObjectId = 0;
                    ImGui::CloseCurrentPopup();
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Cancel", ImVec2(100.0f, 0.0f))) {
                pendingRenameObjectId = 0;
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        // --- Premium Workspace Header ---

        // Header with project name and blue accent bar
        ImGui::PushStyleColor(ImGuiCol_ChildBg, kSecondaryBackground);
        ImGui::BeginChild("WorkspaceHeader", ImVec2(0, 36), true);
        // Glass accent bar at top
        ImGui::GetWindowDrawList()->AddRectFilled(
            ImGui::GetCursorScreenPos(),
            ImVec2(ImGui::GetWindowWidth(), 4.0f),
            kElectricBlue,
            0.0f);
        ImGui::SetCursorPosY(8.0f);
        ImGui::TextColored(kPrimaryText, "GAME ENGINE");
        ImGui::SameLine(ImGui::GetWindowWidth() - 200.0f);
        ImGui::PushStyleColor(ImGuiCol_Text, kSecondaryText);
        ImGui::Text("%s", projectName.c_str());
        ImGui::PopStyleColor();
        ImGui::EndChild();

        // --- Premium Toolbar with Glass-like Panel ---

        ImGui::BeginChild("Toolbar", ImVec2(0, 48), true);

        // Toolbar background with glass effect
        ImGui::PushStyleColor(ImGuiCol_ChildBg, kSecondaryBackground);

        // Left section: File actions
        // Save button with glass effect
        ImGui::PushStyleColor(ImGuiCol_Button, kSecondaryBackground);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, kElectricBlue);
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, kSapphireBlue);
        if (ImGui::Button("##Save", ImVec2(60.0f, 28.0f))) {
            saveScene(m_sceneFilePath.empty() ? DefaultScenePath : m_sceneFilePath);
        }
        ImGui::PopStyleColor(3);

        // Save tooltip
        ImGui::SetTooltip("Save Scene (Ctrl+S)");

        // Scene path display
        ImGui::SameLine(0.0f, 8.0f);
        ImGui::PushStyleColor(ImGuiCol_FrameBg, kMatteBlack);
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, kSecondaryBackground);
        ImGui::PushStyleColor(ImGuiCol_FrameBgActive, kElectricBlue);
        ImGui::SetNextItemWidth(200.0f);
        ImGui::InputText("##ScenePath", openPath, sizeof(openPath),
            ImGuiInputTextFlags_ReadOnly);
        ImGui::PopStyleColor(3);

        // --- Center Section: Object Creation ---

        ImGui::SameLine(0.0f, 16.0f);

        // Add Object button with premium styling
        ImGui::PushStyleColor(ImGuiCol_Button, kSecondaryBackground);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, kElectricBlue);
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, kSapphireBlue);
        if (ImGui::Button("+##AddObject", ImVec2(32.0f, 32.0f))) {
            ImGui::OpenPopup("AddObjectMenu");
        }
        ImGui::PopStyleColor(3);

        // Tooltip for add button
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("Add Empty Object");
        }

        if (ImGui::BeginPopup("AddObjectMenu")) {
            ImGui::PushStyleColor(ImGuiCol_PopupBg, kSecondaryBackground);
            ImGui::PushStyleColor(ImGuiCol_MenuItemBg, kPanelBackground);
            ImGui::PushStyleColor(ImGuiCol_MenuItemBgHovered, kSecondaryBackground);
            ImGui::PushStyleColor(ImGuiCol_MenuItemBgActive, kElectricBlue);
            ImGui::PushStyleColor(ImGuiCol_Text, kPrimaryText);

            if (ImGui::MenuItem("Empty Object")) {
                GameObject& object = m_scene.CreateObject(ObjectType::Empty, "Empty Object");
                m_selectedObjectId = object.id;
                sceneDirty = true;
            }
            if (ImGui::MenuItem("Cube")) {
                GameObject& object = m_scene.CreateObject(ObjectType::Cube, "Cube");
                m_selectedObjectId = object.id;
                sceneDirty = true;
            }
            if (ImGui::MenuItem("Sphere")) {
                GameObject& object = m_scene.CreateObject(ObjectType::Sphere, "Sphere");
                m_selectedObjectId = object.id;
                sceneDirty = true;
            }
            if (ImGui::MenuItem("Plane")) {
                GameObject& object = m_scene.CreateObject(ObjectType::Plane, "Plane");
                m_selectedObjectId = object.id;
                sceneDirty = true;
            }
            if (ImGui::MenuItem("Camera")) {
                GameObject& object = m_scene.CreateObject(ObjectType::Empty, "Camera");
                object.hasCamera = true;
                m_selectedObjectId = object.id;
                sceneDirty = true;
            }

            ImGui::PopStyleColor(6);
            ImGui::EndPopup();
        }

        // --- Right Section: Play Controls ---

        ImGui::SetCursorPosX(ImGui::GetWindowWidth() - 180.0f);

        // Play/Pause/Stop with premium styling
        ImGui::PushStyleColor(ImGuiCol_Button, kSecondaryBackground);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, kElectricBlue);
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, kSapphireBlue);

        float playBtnW = 56.0f;
        float pauseBtnW = 64.0f;
        float stopBtnW = 52.0f;

        if (!isPlaying) {
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (80.0f - playBtnW) * 0.5f);
            if (ImGui::Button("Play", ImVec2(playBtnW, 26.0f))) startPlayMode();
        } else {
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (80.0f - pauseBtnW) * 0.5f);
            if (ImGui::Button(isPaused ? "Resume" : "Pause", ImVec2(pauseBtnW, 26.0f))) {
                isPaused = !isPaused;
                status = isPaused ? "Play mode paused" : "Play mode resumed";
            }
            ImGui::SameLine(0.0f, 4.0f);
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (80.0f - stopBtnW) * 0.5f);
            if (ImGui::Button("Stop", ImVec2(stopBtnW, 26.0f))) stopPlayMode();
        }

        ImGui::PopStyleColor(3);

        // Status label
        ImGui::SameLine(0.0f, 8.0f);
        ImGui::PushStyleColor(ImGuiCol_Text, kSecondaryText);
        ImGui::TextDisabled("%s", status.c_str());
        ImGui::PopStyleColor();

        // --- Toolbar Right: Tools and Settings ---

        ImGui::SameLine(0.0f, 20.0f);

        // Grid snapping checkbox with premium style
        ImGui::PushStyleColor(ImGuiCol_CheckMark, kElectricBlue);
        ImGui::PushStyleColor(ImGuiCol_FrameBg, kMatteBlack);
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, kSecondaryBackground);
        ImGui::PushStyleColor(ImGuiCol_FrameBgActive, kElectricBlue);
        ImGui::Checkbox("Grid", &gridSnapping);
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Snap translation to 1-unit increments");
        ImGui::PopStyleColor(4);

        ImGui::SameLine(0.0f, 12.0f);

        // Angle snapping checkbox
        ImGui::PushStyleColor(ImGuiCol_CheckMark, kElectricBlue);
        ImGui::PushStyleColor(ImGuiCol_FrameBg, kMatteBlack);
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, kSecondaryBackground);
        ImGui::PushStyleColor(ImGuiCol_FrameBgActive, kElectricBlue);
        ImGui::Checkbox("Angle", &rotationSnapping);
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Snap rotation to 15-degree increments");
        ImGui::PopStyleColor(4);

        ImGui::SameLine(0.0f, 24.0f);

        // Perspective/Orthographic toggle
        ImGui::PushStyleColor(ImGuiCol_Button, kSecondaryBackground);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, kElectricBlue);
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, kSapphireBlue);
        if (ImGui::Button("Persp", ImVec2(50.0f, 22.0f))) {}
        ImGui::PopStyleColor(3);

        ImGui::SameLine(0.0f, 6.0f);

        // Wireframe toggle
        ImGui::PushStyleColor(ImGuiCol_Button, kSecondaryBackground);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, kElectricBlue);
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, kSapphireBlue);
        if (ImGui::Button("Wire", ImVec2(44.0f, 22.0f))) {}
        ImGui::PopStyleColor(3);

        ImGui::EndChild();
        ImGui::PopStyleColor();  // Pop ChildBg

        // --- Editor UI -------------------------------------------------------
        // Use the new EditorUI system for complete collapsible/resizable panels
        // The old layout code is disabled to avoid conflicts; re-enable if needed
        m_editor.Draw();
        
        // Old layout code disabled - EditorUI::Draw() handles all panels
        // Uncomment below to use legacy layout system
        /*
        // --- Split workspace ------------------------------------------------
        const ImVec2 available = ImGui::GetContentRegionAvail();
        const float splitterWidth = 5.0f;
        const float outlinerMaxWidth = std::max(190.0f, std::min(360.0f, available.x * 0.34f));
        const float inspectorMaxWidth = std::max(230.0f, std::min(400.0f, available.x * 0.38f));
        const float bottomMaxHeight = std::max(155.0f, std::min(420.0f, available.y * 0.55f));
        outlinerWidth = std::clamp(outlinerWidth, 190.0f, outlinerMaxWidth);
        inspectorWidth = std::clamp(inspectorWidth, 230.0f, inspectorMaxWidth);
        bottomHeight = std::clamp(bottomHeight, 155.0f, bottomMaxHeight);
        const float leftWidth = showOutliner ? outlinerWidth : 0.0f;
        const float rightWidth = showInspector ? inspectorWidth : 0.0f;
        const float horizontalSplitterHeight = showBottomPanel ? 5.0f : 0.0f;
        const float browserHeight = showBottomPanel ? bottomHeight : 0.0f;
        const int visibleVerticalSplitters = static_cast<int>(showOutliner) + static_cast<int>(showInspector);
        const float workHeight = std::max(120.0f,
            available.y - browserHeight - horizontalSplitterHeight);
        const float centerWidth = std::max(100.0f,
            available.x - leftWidth - rightWidth - splitterWidth * visibleVerticalSplitters);

        if (showOutliner) {
        ImGui::BeginChild("Outliner", ImVec2(leftWidth, workHeight), true);
        ...
        const std::string objectCount = std::to_string(m_scene.GetObjects().size()) + " OBJECTS";
        DrawPanelHeading("OUTLINER", objectCount.c_str());
        ImGui::SameLine();
        const float headerWidth = ImGui::GetContentRegionAvail().x;
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + headerWidth - 30.0f);
        if (ImGui::SmallButton("+")) ImGui::OpenPopup("Add Object");
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Add object");
        if (ImGui::BeginPopup("Add Object")) {
            const auto addObject = [&](ObjectType type, const char* name) {
                GameObject& object = m_scene.CreateObject(type, name);
                m_selectedObjectId = object.id;
                sceneDirty = true;
                status = std::string("Created ") + name;
                ImGui::CloseCurrentPopup();
            };
            if (ImGui::MenuItem("Empty Object")) addObject(ObjectType::Empty, "Empty Object");
            if (ImGui::MenuItem("Cube")) addObject(ObjectType::Cube, "Cube");
            if (ImGui::MenuItem("Sphere")) addObject(ObjectType::Sphere, "Sphere");
            if (ImGui::MenuItem("Plane")) addObject(ObjectType::Plane, "Plane");
            ImGui::EndPopup();
        }

        ImGui::SetNextItemWidth(-1.0f);
        ImGui::InputTextWithHint("##HierarchySearch", "Search", hierarchySearch, IM_ARRAYSIZE(hierarchySearch));

        std::string lowerSearch = hierarchySearch;
        std::transform(lowerSearch.begin(), lowerSearch.end(), lowerSearch.begin(),
            [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });

        const bool sceneOpen = IconTreeNode("##SceneRoot",
            ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_SpanFullWidth,
            Icon::Folder, m_scene.GetName().c_str());
        if (ImGui::IsItemClicked()) m_selectedObjectId = 0;
        if (ImGui::IsItemHovered()) {
            ImGui::SameLine();
            ImGui::SetCursorPosX(ImGui::GetWindowWidth() - 28.0f);
            if (ImGui::SmallButton("+##SceneRoot")) ImGui::OpenPopup("SceneRootAdd");
            if (ImGui::IsItemHovered()) ImGui::SetTooltip("Add Lua script");
        }
        if (ImGui::BeginPopup("SceneRootAdd")) {
            if (ImGui::MenuItem("Lua Script")) createLuaScript(0, {});
            ImGui::EndPopup();
        }
        if (sceneOpen) {
            if (m_selectedObjectId != 0 &&
                !ImGui::GetIO().WantTextInput &&
                IsKeyPressed(KEY_F2)) {
                if (GameObject* selected = m_scene.FindObject(m_selectedObjectId)) {
                    pendingRenameObjectId = selected->id;
                    std::snprintf(pendingRenameObjectName,
                        sizeof(pendingRenameObjectName), "%s", selected->name.c_str());
                    ImGui::OpenPopup("Rename Object");
                }
            }
            for (const GameObject& object : m_scene.GetObjects()) {
                std::string lowerName = object.name;
                std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(),
                    [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
                if (!lowerSearch.empty() && lowerName.find(lowerSearch) == std::string::npos) continue;

                Icon objectIcon = Icon::Empty;
                if (object.type == ObjectType::Cube) objectIcon = Icon::Cube;
                else if (object.type == ObjectType::Sphere) objectIcon = Icon::Sphere;
                else if (object.type == ObjectType::Plane) objectIcon = Icon::Plane;

                const std::string nodeId = "##Object" + std::to_string(object.id);
                ImGuiTreeNodeFlags nodeFlags = ImGuiTreeNodeFlags_SpanFullWidth |
                    (object.id == m_selectedObjectId ? ImGuiTreeNodeFlags_Selected : 0);
                if (!object.hasScript) {
                    nodeFlags |= ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;
                } else {
                    nodeFlags |= ImGuiTreeNodeFlags_DefaultOpen;
                }
                const bool objectOpen = IconTreeNode(
                    nodeId.c_str(), nodeFlags, objectIcon, object.name.c_str());
                if (ImGui::IsItemClicked()) m_selectedObjectId = object.id;
                if (objectOpen && object.hasScript) {
                    std::filesystem::path scriptPath;
                    if (!object.script.sourcePath.empty()) {
                        scriptPath = resolveScriptPath(object.script.sourcePath);
                    }
                    const std::string scriptName = scriptPath.empty()
                        ? "Lua Script"
                        : scriptPath.filename().string();
                    const std::string scriptNodeId =
                        "##ObjectLuaScript" + std::to_string(object.id);
                    IconTreeNode(scriptNodeId.c_str(),
                        ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen |
                        ImGuiTreeNodeFlags_SpanFullWidth,
                        Icon::Code, scriptName.c_str());
                    if (ImGui::IsItemClicked()) {
                        m_selectedObjectId = object.id;
                        if (GameObject* mutableObject = m_scene.FindObject(object.id)) {
                            openSceneScript(*mutableObject);
                        }
                    }
                    if (ImGui::IsItemHovered()) {
                        ImGui::SetTooltip("Open Lua script");
                    }
                    if (ImGui::BeginPopupContextItem(
                            ("ObjectLuaScriptContext" + std::to_string(object.id)).c_str())) {
                        if (ImGui::MenuItem("Open Script")) {
                            m_selectedObjectId = object.id;
                            if (GameObject* mutableObject = m_scene.FindObject(object.id)) {
                                openSceneScript(*mutableObject);
                            }
                        }
                        if (ImGui::MenuItem("Rename Script")) {
                            pendingRenameScriptPath = scriptPath;
                            const std::string baseName = scriptPath.empty()
                                ? "Lua Script"
                                : scriptPath.stem().string();
                            std::snprintf(pendingRenameScriptName,
                                sizeof(pendingRenameScriptName), "%s", baseName.c_str());
                            ImGui::OpenPopup("Rename Lua Script");
                        }
                        if (!isPlaying && ImGui::MenuItem("Remove Lua Script")) {
                            if (GameObject* mutableObject = m_scene.FindObject(object.id)) {
                                mutableObject->hasScript = false;
                                sceneDirty = true;
                                status = "Removed Lua script";
                            }
                        }
                        ImGui::EndPopup();
                    }
                }
                if (objectOpen && object.hasScript) ImGui::TreePop();

                if (ImGui::BeginPopupContextItem(("ObjectContext" + std::to_string(object.id)).c_str())) {
                    if (ImGui::MenuItem("Rename")) {
                        pendingRenameObjectId = object.id;
                        std::snprintf(pendingRenameObjectName,
                            sizeof(pendingRenameObjectName), "%s", object.name.c_str());
                        ImGui::OpenPopup("Rename Object");
                    }
                    if (!object.hasScript && ImGui::MenuItem("Add Lua Script")) {
                        m_selectedObjectId = object.id;
                        createLuaScript(object.id, {});
                    } else if (object.hasScript) {
                        if (ImGui::MenuItem("Open Lua Script")) {
                            m_selectedObjectId = object.id;
                            if (GameObject* mutableObject = m_scene.FindObject(object.id)) {
                                openSceneScript(*mutableObject);
                            }
                        }
                        if (!isPlaying && ImGui::MenuItem("Remove Lua Script")) {
                            if (GameObject* mutableObject = m_scene.FindObject(object.id)) {
                                mutableObject->hasScript = false;
                                sceneDirty = true;
                                status = "Removed Lua script";
                            }
                        }
                    }
                    ImGui::Separator();
                    if (ImGui::MenuItem("Duplicate")) pendingHierarchyDuplicateId = object.id;
                    if (ImGui::MenuItem("Delete")) pendingHierarchyDeleteId = object.id;
                    ImGui::EndPopup();
                }
            }

            if (pendingHierarchyDuplicateId != 0) {
                const GameObject* source = m_scene.FindObject(pendingHierarchyDuplicateId);
                if (source != nullptr) {
                    const GameObject sourceCopy = *source;
                    GameObject& copy = m_scene.CreateObject(sourceCopy.type, sourceCopy.name + " Copy");
                    copy.transform = sourceCopy.transform;
                    copy.transform.position.x += 1.0f;
                    copy.hasMeshRenderer = sourceCopy.hasMeshRenderer;
                    copy.meshRenderer = sourceCopy.meshRenderer;
                    copy.hasCamera = sourceCopy.hasCamera;
                    copy.camera = sourceCopy.camera;
                    copy.hasLight = sourceCopy.hasLight;
                    copy.light = sourceCopy.light;
                    copy.hasRigidBody = sourceCopy.hasRigidBody;
                    copy.rigidBody = sourceCopy.rigidBody;
                    copy.hasCollider = sourceCopy.hasCollider;
                    copy.collider = sourceCopy.collider;
                    copy.hasScript = sourceCopy.hasScript;
                    copy.script = sourceCopy.script;
                    m_selectedObjectId = copy.id;
                    sceneDirty = true;
                }
                pendingHierarchyDuplicateId = 0;
            }
            if (pendingHierarchyDeleteId != 0) {
                const GameObject* target = m_scene.FindObject(pendingHierarchyDeleteId);
                if (target != nullptr) {
                    status = "Deleted " + target->name;
                    m_scene.RemoveObject(pendingHierarchyDeleteId);
                    if (m_selectedObjectId == pendingHierarchyDeleteId) m_selectedObjectId = 0;
                    sceneDirty = true;
                }
                pendingHierarchyDeleteId = 0;
            }

            ImGui::TreePop();
        }
        ImGui::EndChild();
        ImGui::SameLine(0.0f, 0.0f);
        EditorUI::DrawSplitter("Outliner splitter", true, &outlinerWidth,
            190.0f, outlinerMaxWidth, splitterWidth);
        }

        if (showOutliner) ImGui::SameLine(0.0f, 0.0f);
        ImGui::BeginChild("Center", ImVec2(centerWidth, workHeight), true);
        // The center workspace switches between Scene View and Lua Script content.
        ImGui::BeginChild("CenterTabs", ImVec2(0.0f, 29.0f), false);
        if (ImGui::Selectable("Scene", centerWorkspaceTab == 0,
                ImGuiSelectableFlags_None, ImVec2(92.0f, 24.0f))) {
            centerWorkspaceTab = 0;
        }
        ImGui::SameLine(0.0f, 3.0f);
        if (ImGui::Selectable("Lua Script", centerWorkspaceTab == 1,
                ImGuiSelectableFlags_None, ImVec2(112.0f, 24.0f))) {
            centerWorkspaceTab = 1;
            scriptEditorOpen = scriptWorkspace.Active() != nullptr;
        }
        ImGui::EndChild();

        if (centerWorkspaceTab == 1) {
            EditorUI::LuaScriptDocument* document = scriptWorkspace.Active();
            const bool ctrlHeld =
                ImGui::GetIO().KeyCtrl ||
                IsKeyDown(KEY_LEFT_CONTROL) ||
                IsKeyDown(KEY_RIGHT_CONTROL);
            if (ctrlHeld &&
                (IsKeyPressed(KEY_EQUAL) || IsKeyPressed(KEY_KP_ADD))) {
                luaEditorFontSize = std::clamp(luaEditorFontSize + 1.0f, 10.0f, 24.0f);
            }
            if (ctrlHeld &&
                (IsKeyPressed(KEY_MINUS) || IsKeyPressed(KEY_KP_SUBTRACT))) {
                luaEditorFontSize = std::clamp(luaEditorFontSize - 1.0f, 10.0f, 24.0f);
            }
            if (ctrlHeld && IsKeyPressed(KEY_ZERO)) {
                luaEditorFontSize = 15.0f;
            }
            if (ctrlHeld && ImGui::IsWindowHovered() &&
                ImGui::GetIO().MouseWheel != 0.0f) {
                luaEditorFontSize = std::clamp(
                    luaEditorFontSize +
                    (ImGui::GetIO().MouseWheel > 0.0f ? 1.0f : -1.0f),
                    10.0f, 24.0f);
            }
            if (document == nullptr) {
                ImGui::TextDisabled("No Lua script open.");
                ImGui::TextWrapped(
                    "Add or open a Lua script from the object context menu.");
            } else {
                if (ImGui::Button("Save")) {
                    if (document->filePath.empty()) {
                        std::snprintf(saveScriptAsPath, sizeof(saveScriptAsPath),
                            "Scripts/%s.lua", document->title.c_str());
                        ImGui::OpenPopup("Save Lua Script As");
                    } else {
                        saveScriptDocument(*document, false);
                    }
                }
                ImGui::SameLine();
                if (ImGui::Button("Save As...")) {
                    std::snprintf(saveScriptAsPath, sizeof(saveScriptAsPath), "%s",
                        document->filePath.empty()
                            ? ("Scripts/" + document->title + ".lua").c_str()
                            : document->filePath.string().c_str());
                    ImGui::OpenPopup("Save Lua Script As");
                }
                ImGui::SameLine();
                if (ImGui::Button("Reload") && !document->filePath.empty()) {
                    std::string reloadError;
                    if (scriptWorkspace.Reload(*document, reloadError)) {
                        status = "Reloaded Lua script";
                    } else {
                        status = "Script reload failed: " + reloadError;
                    }
                }
                ImGui::SameLine();
                if (ImGui::Button("Check")) validateScriptDocument(*document);
                ImGui::SameLine();
                if (ImGui::Button(showCompletions ? "Hide Complete" : "Complete")) {
                    showCompletions = !showCompletions;
                }
                ImGui::SameLine();
                ImGui::Checkbox("Auto##LuaAutoWindow", &luaAutoComplete.enabled);
                ImGui::SameLine();
                ImGui::TextDisabled(
                    "Zoom %d%%",
                    static_cast<int>(std::round(
                        luaEditorFontSize / 15.0f * 100.0f)));
                ImGui::Separator();
                if (m_codeFont != nullptr) {
                    ImGui::PushFont(m_codeFont, luaEditorFontSize);
                }
                {
                    TextEditor& autoWidget = document->editor->Widget();
                    UpdateLuaAutoComplete(luaAutoComplete, autoWidget,
                        ImGui::IsWindowFocused(ImGuiFocusedFlags_ChildWindows));
                    const bool autoUsedKey = HandleLuaAutoCompleteKeys(luaAutoComplete, autoWidget);
                    autoWidget.SetHandleKeyboardInputs(!autoUsedKey);
                    autoWidget.Render("InEngineLuaCodeEditor", ImVec2(0.0f, -1.0f), false);
                    autoWidget.SetHandleKeyboardInputs(true);
                }
                const ImVec2 autoAreaMin = ImGui::GetItemRectMin();
                const ImVec2 autoAreaMax = ImGui::GetItemRectMax();
                if (m_codeFont != nullptr) ImGui::PopFont();
                DrawLuaAutoComplete(luaAutoComplete, autoAreaMin, autoAreaMax);
                if (showCompletions ||
                    (ImGui::GetIO().KeyCtrl &&
                     ImGui::IsKeyPressed(ImGuiKey_Space))) {
                    showCompletions = true;
                    std::string context;
                    std::string typed;
                    int replacementStart = 0;
                    TextEditor& widget = document->editor->Widget();
                    GetLuaCompletionContext(
                        widget, context, typed, replacementStart);
                    const std::vector<std::string> candidates =
                        EditorUI::LuaCodeEditor::CompletionCandidates(context);
                    ImGui::Separator();
                    ImGui::TextDisabled("LUA COMPLETIONS");
                    int shown = 0;
                    for (const std::string& candidate : candidates) {
                        if (!typed.empty() &&
                            candidate.rfind(typed, 0) != 0) continue;
                        if (ImGui::Selectable(candidate.c_str())) {
                            const TextEditor::Coordinates cursor =
                                widget.GetCursorPosition();
                            widget.SetSelection(
                                TextEditor::Coordinates(
                                    cursor.mLine, replacementStart),
                                cursor);
                            widget.InsertText(candidate);
                            showCompletions = false;
                        }
                        if (++shown >= 20) break;
                    }
                    if (shown == 0) ImGui::TextDisabled("No matching suggestions.");
                }
                if (!scriptDiagnostic.empty()) {
                    ImGui::Separator();
                    ImGui::TextWrapped("%s", scriptDiagnostic.c_str());
                }
                if (ImGui::BeginPopupModal("Save Lua Script As", nullptr,
                        ImGuiWindowFlags_AlwaysAutoResize)) {
                    ImGui::TextWrapped("Save this script as a .lua file.");
                    ImGui::SetNextItemWidth(430.0f);
                    ImGui::InputText("Path", saveScriptAsPath,
                        IM_ARRAYSIZE(saveScriptAsPath));
                    if (ImGui::Button("Save", ImVec2(100.0f, 0.0f))) {
                        if (saveScriptDocument(*document, true)) {
                            ImGui::CloseCurrentPopup();
                        }
                    }
                    ImGui::SameLine();
                    if (ImGui::Button("Cancel", ImVec2(100.0f, 0.0f))) {
                        ImGui::CloseCurrentPopup();
                    }
                    ImGui::EndPopup();
                }
            }
        } else {
        ImGui::TextColored(ImVec4(0.84f, 0.85f, 0.87f, 1.0f), "SCENE VIEW");
        ImGui::SameLine();
        ImGui::TextDisabled(wireframe ? "Wireframe" : "Shaded");
        ImGui::SameLine();
        ImGui::TextDisabled("RMB orbit  /  MMB pan  /  Wheel zoom");
        ImGui::SameLine();
        if (ImGui::SmallButton(orthographicView ? "Orthographic" : "Perspective")) {
            orthographicView = !orthographicView;
            camera.projection = orthographicView ? CAMERA_ORTHOGRAPHIC : CAMERA_PERSPECTIVE;
        }
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Toggle perspective / orthographic view");
        ImGui::SameLine(0.0f, 3.0f);
        if (ImGui::SmallButton(wireframe ? "Wire" : "Shaded")) wireframe = !wireframe;
        ImGui::SameLine(0.0f, 3.0f);
        if (ImGui::SmallButton(showGrid ? "Grid on" : "Grid off")) showGrid = !showGrid;
        ImGui::SameLine(0.0f, 3.0f);
        if (ImGui::SmallButton(showGizmos ? "Gizmo on" : "Gizmo off")) showGizmos = !showGizmos;

        ImVec2 imageSize = ImGui::GetContentRegionAvail();
        imageSize.x = std::max(1.0f, imageSize.x);
        imageSize.y = std::max(1.0f, imageSize.y);
        const int viewportWidth = static_cast<int>(imageSize.x);
        const int viewportHeight = static_cast<int>(imageSize.y);
        if (viewportTexture.texture.width != viewportWidth || viewportTexture.texture.height != viewportHeight) {
            UnloadRenderTexture(viewportTexture);
            viewportTexture = LoadRenderTexture(viewportWidth, viewportHeight);
        }

        const ImVec2 imageTopLeft = ImGui::GetCursorScreenPos();
        const ImVec2 mouseScreen = ImGui::GetIO().MousePos;
        const Vector2 mouse = {
            mouseScreen.x - imageTopLeft.x,
            mouseScreen.y - imageTopLeft.y
        };
        const bool mouseInViewport = ImGui::IsWindowHovered() &&
            mouse.x >= 0.0f && mouse.y >= 0.0f &&
            mouse.x < imageSize.x && mouse.y < imageSize.y;
        const float cameraDistance = std::max(0.1f, Vector3Length(
            Vector3Subtract(camera.position, camera.target)));

        if (mouseInViewport && !ImGui::GetIO().WantTextInput) {
            if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
                trackingRightClick = true;
                rightClickDragged = false;
                rightClickMotion = {0.0f, 0.0f};
                rightClickObjectId = PickSceneObject(
                    m_scene, camera, viewportWidth, viewportHeight, {mouse.x, mouse.y});
                rightClickStart = GetMousePosition();
                DisableCursor();
            }

            if (!ImGui::GetIO().WantCaptureKeyboard &&
                !IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
                if (IsKeyPressed(KEY_Q)) selectMode = true;
                if (IsKeyPressed(KEY_E)) gizmoMode = GizmoMode::Rotate;
                if (IsKeyPressed(KEY_R)) gizmoMode = GizmoMode::Scale;
                if (IsKeyPressed(KEY_E) || IsKeyPressed(KEY_R)) selectMode = false;

                Vector3 forward = Vector3Subtract(camera.target, camera.position);
                forward.y = 0.0f;
                forward = Vector3Normalize(forward);
                Vector3 right = Vector3Normalize(Vector3CrossProduct(forward, {0.0f, 1.0f, 0.0f}));
                Vector3 movement = {0.0f, 0.0f, 0.0f};
                if (IsKeyDown(KEY_W)) movement = Vector3Add(movement, forward);
                if (IsKeyDown(KEY_S)) movement = Vector3Subtract(movement, forward);
                if (IsKeyDown(KEY_D)) movement = Vector3Add(movement, right);
                if (IsKeyDown(KEY_A)) movement = Vector3Subtract(movement, right);

                if (Vector3LengthSqr(movement) > 0.0f) {
                    movement = Vector3Normalize(movement);
                    const float sprint = IsKeyDown(KEY_LEFT_SHIFT) ? 3.0f : 1.0f;
                    const float speed = std::max(2.0f, cameraDistance) * 0.8f * GetFrameTime() * sprint;
                    movement = Vector3Scale(movement, speed);
                    camera.position = Vector3Add(camera.position, movement);
                    camera.target = Vector3Add(camera.target, movement);
                }
            }

            if (IsKeyPressed(KEY_F)) {
                GameObject* selected = m_scene.FindObject(m_selectedObjectId);
                if (selected != nullptr) {
                    Vector3 offset = Vector3Subtract(camera.position, camera.target);
                    const float distance = std::max(4.0f, Vector3Length(offset));
                    offset = Vector3Normalize(offset);
                    camera.target = selected->transform.position;
                    camera.position = Vector3Add(camera.target, Vector3Scale(offset, distance));
                    status = "Focused " + selected->name;
                }
            }

            ZoomCamera(camera, GetMouseWheelMove());
        }

        if (trackingRightClick && IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            const Vector2 mouseDelta = GetMouseDelta();
            rightClickMotion.x += mouseDelta.x;
            rightClickMotion.y += mouseDelta.y;
            if (Vector2Length(rightClickMotion) > RightDragThreshold) {
                rightClickDragged = true;
                OrbitCamera(camera, mouseDelta);
            }
        }

        const float gizmoSize = std::clamp(cameraDistance * 0.20f, 0.6f, 2.4f);

        if (activeGizmoAxis >= 0 && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            activeGizmoAxis = -1;
        }

        GameObject* selectedObject = m_scene.FindObject(m_selectedObjectId);
        const bool draggingGizmo = activeGizmoAxis >= 0 && IsMouseButtonDown(MOUSE_BUTTON_LEFT);
        if (draggingGizmo && selectedObject != nullptr) {
            const ImVec2 imguiMouseDelta = ImGui::GetIO().MouseDelta;
            const Vector2 mouseDelta = {imguiMouseDelta.x, imguiMouseDelta.y};
            if (gizmoMode == GizmoMode::Rotate) {
                const Vector2 center = GetWorldToScreenEx(
                    selectedObject->transform.position, camera, viewportWidth, viewportHeight);
                const Vector2 previousOffset = Vector2Subtract(previousGizmoMouse, center);
                const Vector2 currentOffset = Vector2Subtract(
                    {mouse.x, mouse.y}, center);
                float angleDelta = atan2f(currentOffset.y, currentOffset.x) -
                    atan2f(previousOffset.y, previousOffset.x);
                if (angleDelta > PI) angleDelta -= 2.0f * PI;
                if (angleDelta < -PI) angleDelta += 2.0f * PI;
                float* rotation[] = {
                    &selectedObject->transform.rotation.x,
                    &selectedObject->transform.rotation.y,
                    &selectedObject->transform.rotation.z
                };
                *rotation[activeGizmoAxis] += angleDelta * RAD2DEG;
                if (rotationSnapping) {
                    *rotation[activeGizmoAxis] =
                        std::round(*rotation[activeGizmoAxis] / 15.0f) * 15.0f;
                }
            } else {
                const Vector2 center = GetWorldToScreenEx(
                    selectedObject->transform.position, camera, viewportWidth, viewportHeight);
                const Vector2 endpoint = GetWorldToScreenEx(
                    Vector3Add(selectedObject->transform.position,
                        Vector3Scale(AxisVector(activeGizmoAxis), gizmoSize)),
                    camera, viewportWidth, viewportHeight);
                Vector2 screenAxis = Vector2Subtract(endpoint, center);
                const float screenLength = std::max(1.0f, Vector2Length(screenAxis));
                screenAxis = Vector2Scale(screenAxis, 1.0f / screenLength);
                const float pixelsAlongAxis = mouseDelta.x * screenAxis.x + mouseDelta.y * screenAxis.y;
                const float worldDelta = pixelsAlongAxis * gizmoSize / screenLength;
                if (gizmoMode == GizmoMode::Translate) {
                    selectedObject->transform.position = Vector3Add(
                        selectedObject->transform.position,
                        Vector3Scale(AxisVector(activeGizmoAxis), worldDelta));
                    if (gridSnapping) {
                        Vector3& position = selectedObject->transform.position;
                        position.x = std::round(position.x);
                        position.y = std::round(position.y);
                        position.z = std::round(position.z);
                    }
                } else {
                    float* scale[] = {
                        &selectedObject->transform.scale.x,
                        &selectedObject->transform.scale.y,
                        &selectedObject->transform.scale.z
                    };
                    *scale[activeGizmoAxis] = std::max(0.01f,
                        *scale[activeGizmoAxis] + worldDelta);
                }
            }
            previousGizmoMouse = {mouse.x, mouse.y};
            sceneDirty = true;
        } else if (mouseInViewport && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            const Vector2 viewportMouse = {mouse.x, mouse.y};
            selectedObject = m_scene.FindObject(m_selectedObjectId);
            if (selectedObject != nullptr && !selectMode && showGizmos) {
                const GizmoHit gizmoHit = PickGizmoAxis(gizmoMode,
                    selectedObject->transform.position, gizmoSize,
                    camera, viewportWidth, viewportHeight, viewportMouse);
                if (gizmoHit.axis >= 0) {
                    activeGizmoAxis = gizmoHit.axis;
                    previousGizmoMouse = viewportMouse;
                }
            }

            if (activeGizmoAxis < 0) {
                m_selectedObjectId = PickSceneObject(
                    m_scene, camera, viewportWidth, viewportHeight, viewportMouse);
            }
        }

        if (trackingRightClick && IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) {
            if (!rightClickDragged && rightClickObjectId != 0) {
                m_selectedObjectId = rightClickObjectId;
                contextObjectId = rightClickObjectId;
                objectContextPosition = rightClickStart;
                openObjectContext = true;
            }
            trackingRightClick = false;
            rightClickDragged = false;
            EnableCursor();
        }

        if (mouseInViewport && !draggingGizmo && activeGizmoAxis < 0) {
            const Vector2 mouseDelta = GetMouseDelta();
            if (IsMouseButtonDown(MOUSE_BUTTON_MIDDLE) && IsKeyDown(KEY_LEFT_SHIFT)) {
                PanCamera(camera, mouseDelta);
            } else if (IsMouseButtonDown(MOUSE_BUTTON_MIDDLE) ||
                       (IsKeyDown(KEY_LEFT_ALT) && IsMouseButtonDown(MOUSE_BUTTON_LEFT))) {
                OrbitCamera(camera, mouseDelta);
            }
        }

        BeginTextureMode(viewportTexture);
        ClearBackground(Color{42, 45, 52, 255});
        BeginMode3D(camera);
        if (showGrid) {
            DrawEditorGrid();
            DrawLine3D({-2, 0, 0}, {2, 0, 0}, Color{203, 86, 91, 190});
            DrawLine3D({0, 0, -2}, {0, 0, 2}, Color{85, 151, 113, 190});
        }
        for (const GameObject& object : m_scene.GetObjects()) {
            DrawSceneObject(object, object.id == m_selectedObjectId, wireframe);
        }
        selectedObject = m_scene.FindObject(m_selectedObjectId);
        if (selectedObject != nullptr && !selectMode && showGizmos) {
            DrawTransformGizmo(*selectedObject, gizmoMode, gizmoSize);
        }
        EndMode3D();
        EndTextureMode();

        rlImGuiImageRenderTextureFit(&viewportTexture, true);
        if (openObjectContext) {
            ImGui::SetNextWindowPos(
                ImVec2(objectContextPosition.x, objectContextPosition.y), ImGuiCond_Appearing);
            ImGui::OpenPopup("Object Context");
            openObjectContext = false;
        }
        if (ImGui::BeginPopup("Object Context")) {
            GameObject* contextObject = m_scene.FindObject(contextObjectId);
            if (contextObject != nullptr) {
                ImGui::TextDisabled("%s", contextObject->name.c_str());
                ImGui::Separator();
                if (ImGui::MenuItem("Focus", "F")) {
                    Vector3 offset = Vector3Subtract(camera.position, camera.target);
                    const float distance = std::max(4.0f, Vector3Length(offset));
                    offset = Vector3Normalize(offset);
                    camera.target = contextObject->transform.position;
                    camera.position = Vector3Add(camera.target, Vector3Scale(offset, distance));
                }
                if (ImGui::MenuItem("Duplicate")) {
                    const GameObject source = *contextObject;
                    GameObject& copy = m_scene.CreateObject(
                        source.type, source.name + " Copy");
                    copy.transform = source.transform;
                    copy.transform.position.x += 1.0f;
                    copy.hasMeshRenderer = source.hasMeshRenderer;
                    copy.meshRenderer = source.meshRenderer;
                    copy.hasCamera = source.hasCamera;
                    copy.camera = source.camera;
                    copy.hasLight = source.hasLight;
                    copy.light = source.light;
                    copy.hasRigidBody = source.hasRigidBody;
                    copy.rigidBody = source.rigidBody;
                    copy.hasCollider = source.hasCollider;
                    copy.collider = source.collider;
                    copy.hasScript = source.hasScript;
                    copy.script = source.script;
                    m_selectedObjectId = copy.id;
                    sceneDirty = true;
                }
                if (ImGui::MenuItem("Delete")) {
                    m_scene.RemoveObject(contextObjectId);
                    m_selectedObjectId = 0;
                    contextObjectId = 0;
                    sceneDirty = true;
                    status = "Deleted object";
                }
            }
            ImGui::EndPopup();
        }
        }
        ImGui::EndChild();

        // --- Premium Professional Details Inspector ---

        if (showInspector) {
            // Inspector header with accent bar
            ImGui::PushStyleColor(ImGuiCol_ChildBg, kSecondaryBackground);
            ImGui::BeginChild("InspectorHeader", ImVec2(rightWidth, 32), true);
            ImGui::GetWindowDrawList()->AddRectFilled(
                ImGui::GetCursorScreenPos(),
                ImVec2(ImGui::GetWindowWidth(), 3.0f),
                kElectricBlue,
                0.0f);
            ImGui::SetCursorPosY(6.0f);
            ImGui::TextColored(kPrimaryText, "Inspector");
            ImGui::SameLine(rightWidth - 120.0f);
            ImGui::PushStyleColor(ImGuiCol_Text, kSecondaryText);
            if (selectedObject != nullptr) {
                ImGui::Text("%s", selectedObject->name.c_str());
            }
            ImGui::PopStyleColor();
            ImGui::EndChild();

            // Inspector content with splitter
            ImGui::SameLine(0.0f, 0.0f);
            EditorUI::DrawSplitter("Inspector splitter", true, &inspectorWidth,
                260.0f, inspectorMaxWidth, splitterWidth);
            ImGui::SameLine(0.0f, 0.0f);

            // Main inspector child
            ImGui::BeginChild("Details", ImVec2(rightWidth - inspectorWidth, workHeight - 32), true);

            GameObject* selectedObject = m_scene.FindObject(m_selectedObjectId);
            if (selectedObject == nullptr) {
                ImGui::Spacing();
                ImGui::TextDisabled("No object selected");
                ImGui::TextWrapped("Choose an object in the Outliner or click one in the scene view.");
                ImGui::EndChild();
                ImGui::PopStyleColor();
                return;
            }

            // Object name at top
            ImGui::TextColored(kPrimaryText, "%s", selectedObject->name.c_str());
            ImGui::TextDisabled("OBJECT  /  %s", ObjectTypeName(selectedObject->type));
            ImGui::Separator();

            // Transform section with premium controls
            DrawTransformSection(selectedObject);

            // Component section
            DrawComponentSection(selectedObject);

            // Tag and layer section
            DrawTagLayerSection(selectedObject);

            ImGui::EndChild();
            ImGui::PopStyleColor();
        }

            if (selectedObject->hasMeshRenderer) {
                const bool open = ImGui::CollapsingHeader("Mesh Renderer", ImGuiTreeNodeFlags_DefaultOpen);
                if (ImGui::BeginPopupContextItem("Mesh Renderer actions")) {
                    if (ImGui::MenuItem("Remove Component")) {
                        selectedObject->hasMeshRenderer = false;
                        sceneDirty = true;
                    }
                    ImGui::EndPopup();
                }
                if (open && selectedObject->hasMeshRenderer) {
                    sceneDirty |= ImGui::Checkbox("Enabled##Renderer", &selectedObject->meshRenderer.enabled);
                    sceneDirty |= DrawColorControl("Tint", selectedObject->meshRenderer.tint);
                    sceneDirty |= ImGui::Checkbox("Cast shadows", &selectedObject->meshRenderer.castShadows);
                    sceneDirty |= ImGui::Checkbox("Receive shadows", &selectedObject->meshRenderer.receiveShadows);
                }
            }

            if (selectedObject->hasCamera) {
                const bool open = ImGui::CollapsingHeader("Camera", ImGuiTreeNodeFlags_DefaultOpen);
                if (ImGui::BeginPopupContextItem("Camera actions")) {
                    if (ImGui::MenuItem("Remove Component")) {
                        selectedObject->hasCamera = false;
                        sceneDirty = true;
                    }
                    ImGui::EndPopup();
                }
                if (open && selectedObject->hasCamera) {
                    sceneDirty |= ImGui::Checkbox("Enabled##Camera", &selectedObject->camera.enabled);
                    bool primary = selectedObject->camera.primary;
                    if (ImGui::Checkbox("Primary camera", &primary)) {
                        selectedObject->camera.primary = primary;
                        if (primary) {
                            for (const GameObject& object : m_scene.GetObjects()) {
                                if (object.id != selectedObject->id && object.hasCamera) {
                                    m_scene.FindObject(object.id)->camera.primary = false;
                                }
                            }
                        }
                        sceneDirty = true;
                    }
                    if (ImGui::DragFloat("Field of view", &selectedObject->camera.fieldOfView,
                            0.5f, 1.0f, 179.0f, "%.1f deg")) {
                        selectedObject->camera.fieldOfView =
                            std::clamp(selectedObject->camera.fieldOfView, 1.0f, 179.0f);
                        sceneDirty = true;
                    }
                    if (ImGui::DragFloat("Near clip", &selectedObject->camera.nearClip,
                            0.01f, 0.01f, 100.0f, "%.2f")) {
                        selectedObject->camera.nearClip =
                            std::clamp(selectedObject->camera.nearClip, 0.01f, 100.0f);
                        if (selectedObject->camera.farClip <= selectedObject->camera.nearClip)
                            selectedObject->camera.farClip = selectedObject->camera.nearClip + 0.01f;
                        sceneDirty = true;
                    }
                    if (ImGui::DragFloat("Far clip", &selectedObject->camera.farClip,
                            1.0f, 0.02f, 100000.0f, "%.1f")) {
                        selectedObject->camera.farClip =
                            std::max(selectedObject->camera.nearClip + 0.01f,
                                std::min(selectedObject->camera.farClip, 100000.0f));
                        sceneDirty = true;
                    }
                }
            }

            if (selectedObject->hasLight) {
                const bool open = ImGui::CollapsingHeader("Light", ImGuiTreeNodeFlags_DefaultOpen);
                if (ImGui::BeginPopupContextItem("Light actions")) {
                    if (ImGui::MenuItem("Remove Component")) {
                        selectedObject->hasLight = false;
                        sceneDirty = true;
                    }
                    ImGui::EndPopup();
                }
                if (open && selectedObject->hasLight) {
                    sceneDirty |= ImGui::Checkbox("Enabled##Light", &selectedObject->light.enabled);
                    const char* lightTypes[] = {"Directional", "Point", "Spot"};
                    int lightType = static_cast<int>(selectedObject->light.type);
                    if (ImGui::Combo("Light type", &lightType, lightTypes, IM_ARRAYSIZE(lightTypes))) {
                        selectedObject->light.type = static_cast<LightType>(lightType);
                        sceneDirty = true;
                    }
                    sceneDirty |= DrawColorControl("Color", selectedObject->light.color);
                    if (ImGui::DragFloat("Intensity", &selectedObject->light.intensity,
                            0.05f, 0.0f, 100000.0f, "%.2f")) {
                        selectedObject->light.intensity =
                            std::clamp(selectedObject->light.intensity, 0.0f, 100000.0f);
                        sceneDirty = true;
                    }
                    if (selectedObject->light.type != LightType::Directional &&
                        ImGui::DragFloat("Range", &selectedObject->light.range,
                            0.1f, 0.01f, 100000.0f, "%.2f")) {
                        selectedObject->light.range =
                            std::clamp(selectedObject->light.range, 0.01f, 100000.0f);
                        sceneDirty = true;
                    }
                    if (selectedObject->light.type == LightType::Spot) {
                        if (ImGui::DragFloat("Inner cone", &selectedObject->light.innerConeAngle,
                                0.5f, 0.0f, 89.0f, "%.1f deg")) {
                            selectedObject->light.innerConeAngle =
                                std::clamp(selectedObject->light.innerConeAngle, 0.0f, 89.0f);
                            selectedObject->light.outerConeAngle =
                                std::max(selectedObject->light.innerConeAngle, selectedObject->light.outerConeAngle);
                            sceneDirty = true;
                        }
                        if (ImGui::DragFloat("Outer cone", &selectedObject->light.outerConeAngle,
                                0.5f, 1.0f, 90.0f, "%.1f deg")) {
                            selectedObject->light.outerConeAngle =
                                std::clamp(selectedObject->light.outerConeAngle,
                                    selectedObject->light.innerConeAngle, 90.0f);
                            sceneDirty = true;
                        }
                    }
                }
            }

            if (selectedObject->hasRigidBody) {
                const bool open = ImGui::CollapsingHeader("Rigid Body", ImGuiTreeNodeFlags_DefaultOpen);
                if (ImGui::BeginPopupContextItem("Rigid Body actions")) {
                    if (ImGui::MenuItem("Remove Component")) {
                        selectedObject->hasRigidBody = false;
                        sceneDirty = true;
                    }
                    ImGui::EndPopup();
                }
                if (open && selectedObject->hasRigidBody) {
                    sceneDirty |= ImGui::Checkbox("Enabled##RigidBody", &selectedObject->rigidBody.enabled);
                    sceneDirty |= ImGui::Checkbox("Kinematic", &selectedObject->rigidBody.kinematic);
                    if (!selectedObject->rigidBody.kinematic)
                        sceneDirty |= ImGui::Checkbox("Use gravity", &selectedObject->rigidBody.useGravity);
                    if (ImGui::DragFloat("Mass", &selectedObject->rigidBody.mass,
                            0.05f, 0.01f, 100000.0f, "%.2f")) {
                        selectedObject->rigidBody.mass =
                            std::clamp(selectedObject->rigidBody.mass, 0.01f, 100000.0f);
                        sceneDirty = true;
                    }
                    if (ImGui::DragFloat("Linear damping", &selectedObject->rigidBody.linearDamping,
                            0.01f, 0.0f, 1000.0f, "%.3f")) {
                        selectedObject->rigidBody.linearDamping =
                            std::clamp(selectedObject->rigidBody.linearDamping, 0.0f, 1000.0f);
                        sceneDirty = true;
                    }
                    if (ImGui::DragFloat("Angular damping", &selectedObject->rigidBody.angularDamping,
                            0.01f, 0.0f, 1000.0f, "%.3f")) {
                        selectedObject->rigidBody.angularDamping =
                            std::clamp(selectedObject->rigidBody.angularDamping, 0.0f, 1000.0f);
                        sceneDirty = true;
                    }
                }
            }

            if (selectedObject->hasCollider) {
                const bool open = ImGui::CollapsingHeader("Collider", ImGuiTreeNodeFlags_DefaultOpen);
                if (ImGui::BeginPopupContextItem("Collider actions")) {
                    if (ImGui::MenuItem("Remove Component")) {
                        selectedObject->hasCollider = false;
                        sceneDirty = true;
                    }
                    ImGui::EndPopup();
                }
                if (open && selectedObject->hasCollider) {
                    sceneDirty |= ImGui::Checkbox("Enabled##Collider", &selectedObject->collider.enabled);
                    const char* colliderShapes[] = {"Box", "Sphere", "Capsule"};
                    int colliderShape = static_cast<int>(selectedObject->collider.shape);
                    if (ImGui::Combo("Shape", &colliderShape, colliderShapes, IM_ARRAYSIZE(colliderShapes))) {
                        selectedObject->collider.shape = static_cast<ColliderShape>(colliderShape);
                        sceneDirty = true;
                    }
                    sceneDirty |= DrawVector3Control("Center", selectedObject->collider.center, 0.05f);
                    if (selectedObject->collider.shape == ColliderShape::Box) {
                        if (DrawVector3Control("Size", selectedObject->collider.size, 0.05f)) {
                            selectedObject->collider.size.x = std::max(0.01f, selectedObject->collider.size.x);
                            selectedObject->collider.size.y = std::max(0.01f, selectedObject->collider.size.y);
                            selectedObject->collider.size.z = std::max(0.01f, selectedObject->collider.size.z);
                            sceneDirty = true;
                        }
                    } else {
                        if (ImGui::DragFloat("Radius", &selectedObject->collider.radius,
                                0.05f, 0.01f, 10000.0f, "%.2f")) {
                            selectedObject->collider.radius =
                                std::clamp(selectedObject->collider.radius, 0.01f, 10000.0f);
                            sceneDirty = true;
                        }
                        if (selectedObject->collider.shape == ColliderShape::Capsule &&
                            ImGui::DragFloat("Height", &selectedObject->collider.height,
                                0.05f, 0.02f, 10000.0f, "%.2f")) {
                            selectedObject->collider.height =
                                std::max(selectedObject->collider.height,
                                    selectedObject->collider.radius * 2.0f);
                            sceneDirty = true;
                        }
                    }
                    sceneDirty |= ImGui::Checkbox("Is trigger", &selectedObject->collider.isTrigger);
                }
            }

            ImGui::Separator();

            // Draw property groups in expandable sections
            DrawPropertyGroup("Transform", [&]() {
                sceneDirty |= DrawVector3Control("Position", selectedObject->transform.position, 0.1f);
                sceneDirty |= DrawVector3Control("Rotation", selectedObject->transform.rotation, 1.0f);
                sceneDirty |= DrawVector3Control("Scale", selectedObject->transform.scale, 0.1f);
            });

            DrawPropertyGroup("Component", [&]() {
                // Add Component button
                if (ImGui::Button("Add Component", ImVec2(-1, 0))) {
                    ImGui::OpenPopup("Add Component");
                }
                if (ImGui::BeginPopup("Add Component")) {
                    if (!selectedObject->hasMeshRenderer && ImGui::MenuItem("Mesh Renderer")) {
                        selectedObject->hasMeshRenderer = true;
                        sceneDirty = true;
                    }
                    if (!selectedObject->hasCamera && ImGui::MenuItem("Camera")) {
                        selectedObject->hasCamera = true;
                        sceneDirty = true;
                    }
                    if (!selectedObject->hasLight && ImGui::MenuItem("Light")) {
                        selectedObject->hasLight = true;
                        sceneDirty = true;
                    }
                    if (!selectedObject->hasRigidBody && ImGui::MenuItem("Rigid Body")) {
                        selectedObject->hasRigidBody = true;
                        sceneDirty = true;
                    }
                    if (!selectedObject->hasCollider && ImGui::MenuItem("Collider")) {
                        selectedObject->hasCollider = true;
                        sceneDirty = true;
                    }
                    ImGui::EndPopup();
                }

                if (selectedObject->hasMeshRenderer) {
                    DrawPropertyGroup("Mesh Renderer", [&]() {
                        // Material selection
                        const char* materialNames[] = {"Standard", "PBR", "Unlit"};
                        int matIndex = 0; // placeholder
                        ImGui::Combo("Material", &matIndex, materialNames, IM_ARRAYSIZE(materialNames));

                        // Map inputs
                        if (ImGui::Button("##MapsButton")) {
                            ImGui::OpenPopup("MapsPopup");
                        }
                        if (ImGui::BeginPopup("MapsPopup")) {
                            if (ImGui::MenuItem("Albedo Map")) {}
                            if (ImGui::MenuItem("Normal Map")) {}
                            if (ImGui::MenuItem("Roughness Map")) {}
                            if (ImGui::MenuItem("Metallic Map")) {}
                            ImGui::EndPopup();
                        }

                        // Basic material settings
                        sceneDirty |= ImGui::Checkbox("Enabled", &selectedObject->meshRenderer.enabled);
                        sceneDirty |= DrawColorControl("Emissive Color", selectedObject->meshRenderer.emissiveColor);
                        sceneDirty |= DragFloatControl("Roughness", selectedObject->meshRenderer.roughness, 0.05f, 0.0f, 1.0f);
                        sceneDirty |= DragFloatControl("Metallic", selectedObject->meshRenderer.metallic, 0.05f, 0.0f, 1.0f);
                    });
                }

                if (selectedObject->hasCamera) {
                    DrawPropertyGroup("Camera", [&]() {
                        sceneDirty |= ImGui::Checkbox("Enabled##Camera", &selectedObject->camera.enabled);
                        bool primary = selectedObject->camera.primary;
                        if (ImGui::Checkbox("Primary camera", &primary)) {
                            selectedObject->camera.primary = primary;
                            if (primary) {
                                for (const GameObject& object : m_scene.GetObjects()) {
                                    if (object.id != selectedObject->id && object.hasCamera) {
                                        m_scene.FindObject(object.id)->camera.primary = false;
                                    }
                                }
                            }
                            sceneDirty = true;
                        }
                        sceneDirty |= DragFloatControl("Field of view", selectedObject->camera.fieldOfView, 0.5f, 1.0f, 179.0f, "%.1f deg");
                        sceneDirty |= DragFloatControl("Near clip", selectedObject->camera.nearClip, 0.01f, 0.01f, 100.0f, "%.2f");
                        sceneDirty |= DragFloatControl("Far clip", selectedObject->camera.farClip, 1.0f, 0.02f, 100000.0f, "%.1f");
                    });
                }

                if (selectedObject->hasLight) {
                    DrawPropertyGroup("Light", [&]() {
                        sceneDirty |= ImGui::Checkbox("Enabled##Light", &selectedObject->light.enabled);
                        const char* lightTypes[] = {"Directional", "Point", "Spot"};
                        int lightType = static_cast<int>(selectedObject->light.type);
                        if (ImGui::Combo("Light type", &lightType, lightTypes, IM_ARRAYSIZE(lightTypes))) {
                            selectedObject->light.type = static_cast<LightType>(lightType);
                            sceneDirty = true;
                        }
                        sceneDirty |= DrawColorControl("Color", selectedObject->light.color);
                        sceneDirty |= DragFloatControl("Intensity", selectedObject->light.intensity, 0.05f, 0.0f, 100000.0f, "%.2f");
                        if (selectedObject->light.type != LightType::Directional) {
                            sceneDirty |= DragFloatControl("Range", selectedObject->light.range, 0.1f, 0.01f, 100000.0f, "%.2f");
                        }
                        if (selectedObject->light.type == LightType::Spot) {
                            sceneDirty |= DragFloatControl("Inner cone", selectedObject->light.innerConeAngle, 0.5f, 0.0f, 89.0f, "%.1f deg");
                            sceneDirty |= DragFloatControl("Outer cone", selectedObject->light.outerConeAngle, 0.5f, 1.0f, 90.0f, "%.1f deg");
                        }
                    });
                }

                if (selectedObject->hasRigidBody) {
                    DrawPropertyGroup("Rigid Body", [&]() {
                        sceneDirty |= ImGui::Checkbox("Enabled##RigidBody", &selectedObject->rigidBody.enabled);
                        sceneDirty |= ImGui::Checkbox("Kinematic", &selectedObject->rigidBody.kinematic);
                        if (!selectedObject->rigidBody.kinematic)
                            sceneDirty |= ImGui::Checkbox("Use gravity", &selectedObject->rigidBody.useGravity);
                        sceneDirty |= DragFloatControl("Mass", selectedObject->rigidBody.mass, 0.05f, 0.01f, 100000.0f, "%.2f");
                        sceneDirty |= DragFloatControl("Linear damping", selectedObject->rigidBody.linearDamping, 0.01f, 0.0f, 1000.0f, "%.3f");
                        sceneDirty |= DragFloatControl("Angular damping", selectedObject->rigidBody.angularDamping, 0.01f, 0.0f, 1000.0f, "%.3f");
                    });
                }

                if (selectedObject->hasCollider) {
                    DrawPropertyGroup("Collider", [&]() {
                        sceneDirty |= ImGui::Checkbox("Enabled##Collider", &selectedObject->collider.enabled);
                        const char* colliderShapes[] = {"Box", "Sphere", "Capsule"};
                        int colliderShape = static_cast<int>(selectedObject->collider.shape);
                        if (ImGui::Combo("Shape", &colliderShape, colliderShapes, IM_ARRAYSIZE(colliderShapes))) {
                            selectedObject->collider.shape = static_cast<ColliderShape>(colliderShape);
                            sceneDirty = true;
                        }
                        sceneDirty |= DrawVector3Control("Center", selectedObject->collider.center, 0.05f);
                        if (selectedObject->collider.shape == ColliderShape::Box) {
                            sceneDirty |= DrawVector3Control("Size", selectedObject->collider.size, 0.05f);
                        } else {
                            sceneDirty |= DragFloatControl("Radius", selectedObject->collider.radius, 0.05f, 0.01f, 10000.0f, "%.2f");
                            if (selectedObject->collider.shape == ColliderShape::Capsule) {
                                sceneDirty |= DragFloatControl("Height", selectedObject->collider.height, 0.05f, 0.02f, 10000.0f, "%.2f");
                            }
                        }
                        sceneDirty |= ImGui::Checkbox("Is trigger", &selectedObject->collider.isTrigger);
                    });
                }
            });

            ImGui::Separator();
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.24f, 0.12f, 0.12f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.38f, 0.15f, 0.15f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.48f, 0.18f, 0.18f, 1.0f));
            if (ImGui::Button("Delete Object", ImVec2(-1, 0))) {
                const std::uint64_t deletedId = selectedObject->id;
                m_scene.RemoveObject(deletedId);
                m_selectedObjectId = 0;
                sceneDirty = true;
                status = "Deleted object";
            }
            ImGui::PopStyleColor(3);
        }

        // Draw an expandable property group with header and body
        auto DrawPropertyGroup = [&](const char* title, std::function<void()> bodyFn) {
            // Header
            ImGui::PushStyleColor(ImGuiCol_Header, kSecondaryBackground);
            ImGui::PushStyleColor(ImGuiCol_HeaderHovered, kElectricBlue);
            ImGui::PushStyleColor(ImGuiCol_HeaderActive, kSapphireBlue);
            
            bool open = ImGui::TreeNodeEx(title, ImGuiTreeNodeFlags_Framed | ImGuiTreeNodeFlags_SpanAvailWidth);
            
            if (open) {
                bodyFn();
                ImGui::TreePop();
            }
            
            ImGui::PopStyleColor(3);
            return open;
        };

        // Draw vector 3 control with premium styling
        auto DrawVector3Control = [&](const char* label, glm::vec3& values, float speed) -> bool {
            ImGui::PushStyleColor(ImGuiCol_FrameBg, kMatteBlack);
            ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, kSecondaryBackground);
            ImGui::PushStyleColor(ImGuiCol_FrameBgActive, kElectricBlue);
            ImGui::PushStyleColor(ImGuiCol_Text, kPrimaryText);
            
            ImGui::SetNextItemWidth(-1.0f);
            bool changed = false;
            
            // Use dummy identifier based on label
            if (ImGui::DragFloat3(label, &values.x, speed)) {
                changed = true;
            }
            
            ImGui::PopStyleColor(4);
            return changed;
        };

        // Draw color control with premium styling
        auto DrawColorControl = [&](const char* label, glm::vec3& color) -> bool {
            ImGui::PushStyleColor(ImGuiCol_FrameBg, kMatteBlack);
            ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, kSecondaryBackground);
            ImGui::PushStyleColor(ImGuiCol_FrameBgActive, kElectricBlue);
            ImGui::PushStyleColor(ImGuiCol_Text, kPrimaryText);
            
            ImGui::SetNextItemWidth(-1.0f);
            bool changed = false;
            
            if (ImGui::ColorEdit3(label, &color.x)) {
                changed = true;
            }
            
            ImGui::PopStyleColor(4);
            return changed;
        };

        // Draw drag float control with premium styling
        auto DragFloatControl = [&](const char* label, float& value, float speed, float minVal, float maxVal, const char* format) -> bool {
            ImGui::PushStyleColor(ImGuiCol_FrameBg, kMatteBlack);
            ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, kSecondaryBackground);
            ImGui::PushStyleColor(ImGuiCol_FrameBgActive, kElectricBlue);
            ImGui::PushStyleColor(ImGuiCol_Text, kPrimaryText);
            
            ImGui::SetNextItemWidth(-1.0f);
            bool changed = false;
            
            if (ImGui::DragFloat(label, &value, speed, minVal, maxVal, format)) {
                changed = true;
            }
            
            ImGui::PopStyleColor(4);
            return changed;
        };

        if (showBottomPanel) {
            // Bottom workspace panel
            ImGui::PushStyleColor(ImGuiCol_ChildBg, kSecondaryBackground);
            ImGui::BeginChild("BottomWorkspace", ImVec2(0, bottomHeight), true);
            
            // Left side: Status and info
            ImGui::SetCursorPosX(8.0f);
            ImGui::TextColored(kPrimaryText, "Status: Ready");
            ImGui::SameLine();
            ImGui::PushStyleColor(ImGuiCol_Text, kSecondaryText);
            ImGui::Text("(0 objects)");
            ImGui::PopStyleColor();
            
            // Scene info
            ImGui::SetCursorPosY(28.0f);
            ImGui::TextColored(ImVec4(0.6f, 0.8f, 0.9f, 1.0f), "Scene: %d objects, %d lights",
                (int)m_app.GetScene().GetObjects().size(),
                (int)std::count_if(m_app.GetScene().GetObjects().begin(), m_app.GetScene().GetObjects().end(),
                    [](const GameObject& o) { return o.hasLight; }));
            
            // Right side: Quick actions
            ImGui::SetCursorPosX(ImGui::GetWindowWidth() - 200.0f - 8.0f);
            ImGui::PushStyleColor(ImGuiCol_Button, kSecondaryBackground);
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, kElectricBlue);
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, kSapphireBlue);
            
            if (ImGui::Button("Play##BottomAction", ImVec2(80, 24))) {
                m_app.SetPlayMode(true);
            }
            ImGui::SameLine(0.0f, 4.0f);
            if (ImGui::Button("Stop##BottomAction", ImVec2(80, 24))) {
                m_app.SetPlayMode(false);
            }
            ImGui::SameLine(0.0f, 4.0f);
            if (ImGui::Button("Step##BottomAction", ImVec2(80, 24))) {
                m_app.StepSimulation();
            }
            
            ImGui::PopStyleColor(3);
            
            // Play mode indicator
            if (m_app.IsPlaying()) {
                ImGui::SameLine(ImGui::GetWindowWidth() - 200.0f);
                ImGui::PushStyleColor(ImGuiCol_Button, kEmeraldGreen);
                ImGui::PushStyleColor(ImGuiCol_Text, kMainBackground);
                ImGui::Button("Playing", ImVec2(60, 24));
                ImGui::PopStyleColor(2);
            }
            
            ImGui::EndChild();
            ImGui::PopStyleColor();
        }

        if (pendingScriptEditorOpen) pendingScriptEditorOpen = false;
        ImGui::SetNextWindowSize(ImVec2(1120.0f, 760.0f), ImGuiCond_Appearing);
        ImGui::SetNextWindowSizeConstraints(ImVec2(760.0f, 440.0f), ImVec2(FLT_MAX, FLT_MAX));
        if (false && scriptEditorOpen &&
            ImGui::Begin("Lua Script Editor", &scriptEditorOpen,
                ImGuiWindowFlags_NoCollapse)) {
            EditorUI::LuaScriptDocument* document = scriptWorkspace.Active();
            if (ImGui::GetIO().KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_S) && document != nullptr) {
                if (document->filePath.empty()) {
                    std::snprintf(saveScriptAsPath, sizeof(saveScriptAsPath),
                        "Scripts/%s.lua", document->title.c_str());
                    ImGui::OpenPopup("Save Lua Script As");
                } else {
                    saveScriptDocument(*document, false);
                }
            }
            ImGui::BeginChild("ScriptWorkspaceToolbar", ImVec2(0.0f, 40.0f), true);
                if (ImGui::Button("New Script")) createLuaScript(0, {});
                ImGui::SameLine();
                ImGui::BeginDisabled(document == nullptr || !document->editor->Widget().CanUndo());
                if (ImGui::Button("Undo")) document->editor->Widget().Undo();
                ImGui::EndDisabled();
                ImGui::SameLine();
                ImGui::BeginDisabled(document == nullptr || !document->editor->Widget().CanRedo());
                if (ImGui::Button("Redo")) document->editor->Widget().Redo();
                ImGui::EndDisabled();
                ImGui::SameLine();
                if (ImGui::Button("Save")) {
                    if (document != nullptr) {
                        if (document->filePath.empty()) {
                            std::snprintf(saveScriptAsPath, sizeof(saveScriptAsPath),
                                "Scripts/%s.lua", document->title.c_str());
                            ImGui::OpenPopup("Save Lua Script As");
                        } else {
                            saveScriptDocument(*document, false);
                        }
                    }
                }
                ImGui::SameLine();
                if (ImGui::Button("Reload") && document != nullptr) {
                    std::string reloadError;
                    if (!scriptWorkspace.Reload(*document, reloadError)) {
                        status = "Script reload failed: " + reloadError;
                    } else {
                        scriptDiagnostic.clear();
                        scriptDiagnosticLine = 0;
                        status = "Reloaded Lua script";
                    }
                }
                ImGui::SameLine();
                if (ImGui::Button("Save As...") && document != nullptr) {
                    std::snprintf(saveScriptAsPath, sizeof(saveScriptAsPath), "%s",
                        document->filePath.empty()
                            ? ("Scripts/" + document->title + ".lua").c_str()
                            : document->filePath.string().c_str());
                    ImGui::OpenPopup("Save Lua Script As");
                }
                ImGui::SameLine();
                ImGui::SetNextItemWidth(150.0f);
                ImGui::InputTextWithHint("##LuaFind", "Find", scriptFindText, IM_ARRAYSIZE(scriptFindText));
                ImGui::SameLine();
                if (ImGui::Button("Find Next") && document != nullptr) {
                    FindLuaText(document->editor->Widget(), scriptFindText);
                }
                ImGui::SameLine();
                ImGui::SetNextItemWidth(130.0f);
                ImGui::InputTextWithHint("##LuaReplace", "Replace with", scriptReplaceText, IM_ARRAYSIZE(scriptReplaceText));
                ImGui::SameLine();
                if (ImGui::Button("Replace") && document != nullptr) {
                    TextEditor& widget = document->editor->Widget();
                    if (widget.GetSelectedText() != scriptFindText) {
                        FindLuaText(widget, scriptFindText);
                    }
                    if (!scriptFindText[0] || widget.GetSelectedText() == scriptFindText) {
                        widget.InsertText(scriptReplaceText);
                    }
                }
                ImGui::SameLine();
                if (ImGui::Button("Complete")) showCompletions = !showCompletions;
                ImGui::SameLine();
                ImGui::Checkbox("Auto##LuaAutoPanel", &luaAutoComplete.enabled);
                ImGui::SameLine();
                if (ImGui::Button("Check") && document != nullptr) {
                    validateScriptDocument(*document);
                    TextEditor::ErrorMarkers markers;
                    if (scriptDiagnosticLine > 0) markers[scriptDiagnosticLine] = scriptDiagnostic;
                    document->editor->Widget().SetErrorMarkers(markers);
                }
                ImGui::SameLine();
                if (ImGui::Button(showApiReference ? "Hide API" : "Show API")) {
                    showApiReference = !showApiReference;
                }
            ImGui::EndChild();

            ImGui::BeginChild("LuaScriptTabs", ImVec2(0.0f, 31.0f), false);
            int closeScriptIndex = -1;
            for (std::size_t index = 0; index < scriptWorkspace.Documents().size(); ++index) {
                EditorUI::LuaScriptDocument& tab = *scriptWorkspace.Documents()[index];
                ImGui::PushID(static_cast<int>(index));
                if (index > 0) ImGui::SameLine(0.0f, 3.0f);
                const std::string label = tab.title + (tab.IsDirty() ? " *" : "");
                if (ImGui::Selectable(label.c_str(), scriptWorkspace.ActiveIndex() == index,
                        ImGuiSelectableFlags_None, ImVec2(160.0f, 25.0f))) {
                    scriptWorkspace.SetActiveIndex(index);
                    document = scriptWorkspace.Active();
                }
                ImGui::SameLine(0.0f, 2.0f);
                if (ImGui::SmallButton("x")) closeScriptIndex = static_cast<int>(index);
                ImGui::PopID();
            }
            ImGui::EndChild();
            if (closeScriptIndex >= 0) {
                EditorUI::LuaScriptDocument& closing =
                    *scriptWorkspace.Documents()[static_cast<std::size_t>(closeScriptIndex)];
                if (closing.IsDirty()) {
                    pendingScriptCloseIndex = closeScriptIndex;
                    ImGui::OpenPopup("Unsaved Script Changes");
                } else {
                    scriptWorkspace.Close(static_cast<std::size_t>(closeScriptIndex));
                }
            }

            document = scriptWorkspace.Active();
            if (document == nullptr) {
                ImGui::TextDisabled("Open a Lua file from the Content Browser or create a script to begin.");
            } else {
                ImGui::TextDisabled("%s", document->filePath.empty()
                    ? "Embedded in the current scene"
                    : document->filePath.string().c_str());
                ImGui::SameLine();
                const TextEditor::Coordinates cursor = document->editor->Widget().GetCursorPosition();
                ImGui::TextDisabled("Ln %d, Col %d", cursor.mLine + 1, cursor.mColumn + 1);
                ImGui::Separator();

                ImGui::BeginChild("LuaEditorExplorer", ImVec2(185.0f, -1.0f), true);
                ImGui::TextUnformatted("SCRIPT EXPLORER");
                ImGui::SetNextItemWidth(-1.0f);
                ImGui::InputTextWithHint("##ScriptSearch", "Filter scripts",
                    scriptExplorerSearch, IM_ARRAYSIZE(scriptExplorerSearch));
                std::error_code scriptDirectoryError;
                const std::filesystem::path scriptsDirectory = projectRoot / "Scripts";
                if (std::filesystem::is_directory(scriptsDirectory, scriptDirectoryError)) {
                    std::vector<std::filesystem::path> scriptFiles;
                    std::filesystem::recursive_directory_iterator iterator(
                        scriptsDirectory, std::filesystem::directory_options::skip_permission_denied,
                        scriptDirectoryError);
                    const std::filesystem::recursive_directory_iterator end;
                    while (!scriptDirectoryError && iterator != end) {
                        std::error_code entryError;
                        if (!iterator->is_symlink(entryError) && !entryError &&
                            iterator->is_regular_file(entryError) &&
                            iterator->path().extension() == ".lua" && !entryError) {
                            scriptFiles.push_back(iterator->path());
                        }
                        iterator.increment(scriptDirectoryError);
                    }
                    std::sort(scriptFiles.begin(), scriptFiles.end());
                    const std::string query = scriptExplorerSearch;
                    for (const auto& path : scriptFiles) {
                        const std::string name = path.lexically_relative(scriptsDirectory).string();
                        if (!query.empty() && name.find(query) == std::string::npos) continue;
                        if (ImGui::Selectable(name.c_str())) openScriptFile(path);
                        if (ImGui::BeginPopupContextItem(
                                ("LuaExplorerFileContext" + path.string()).c_str())) {
                            if (ImGui::MenuItem("Open Script")) openScriptFile(path);
                            if (ImGui::MenuItem("Rename")) {
                                pendingRenameScriptPath = path;
                                std::snprintf(pendingRenameScriptName,
                                    sizeof(pendingRenameScriptName), "%s",
                                    path.stem().string().c_str());
                                ImGui::OpenPopup("Rename Lua Script");
                            }
                            ImGui::EndPopup();
                        }
                    }
                    if (ImGui::BeginPopupContextWindow(
                            "LuaScriptExplorerBlank",
                            ImGuiPopupFlags_MouseButtonRight)) {
                        if (ImGui::MenuItem("Add New Lua Script")) {
                            createLuaScript(0, scriptsDirectory);
                        }
                        ImGui::EndPopup();
                    }
                } else if (scriptDirectoryError) {
                    ImGui::TextWrapped("Scripts folder error: %s", scriptDirectoryError.message().c_str());
                } else {
                    ImGui::TextDisabled("No Scripts folder yet.");
                }
                ImGui::EndChild();
                ImGui::SameLine(0.0f, 5.0f);

                const float apiWidth = showApiReference ? 260.0f : 0.0f;
                const float editorWidth = std::max(180.0f,
                    ImGui::GetContentRegionAvail().x - apiWidth - (showApiReference ? 5.0f : 0.0f));
                ImGui::BeginChild("LuaEditorMain", ImVec2(editorWidth, -1.0f), true);
                if (m_codeFont != nullptr) ImGui::PushFont(m_codeFont);
                {
                    TextEditor& autoWidget = document->editor->Widget();
                    UpdateLuaAutoComplete(luaAutoComplete, autoWidget,
                        ImGui::IsWindowFocused(ImGuiFocusedFlags_ChildWindows));
                    const bool autoUsedKey = HandleLuaAutoCompleteKeys(luaAutoComplete, autoWidget);
                    autoWidget.SetHandleKeyboardInputs(!autoUsedKey);
                    autoWidget.Render("LuaCodeEditor", ImVec2(0.0f, -1.0f), false);
                    autoWidget.SetHandleKeyboardInputs(true);
                }
                const ImVec2 autoAreaMin = ImGui::GetItemRectMin();
                const ImVec2 autoAreaMax = ImGui::GetItemRectMax();
                if (m_codeFont != nullptr) ImGui::PopFont();
                DrawLuaAutoComplete(luaAutoComplete, autoAreaMin, autoAreaMax);

                if (showCompletions ||
                    (ImGui::GetIO().KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_Space))) {
                    showCompletions = true;
                    std::string context;
                    std::string typed;
                    int replacementStart = 0;
                    TextEditor& widget = document->editor->Widget();
                    GetLuaCompletionContext(widget, context, typed, replacementStart);
                    std::vector<std::string> candidates =
                        EditorUI::LuaCodeEditor::CompletionCandidates(context);
                    ImGui::Separator();
                    ImGui::TextDisabled("LUA COMPLETIONS");
                    ImGui::BeginChild("LuaCompletions", ImVec2(0.0f, 112.0f), true);
                    int shown = 0;
                    for (const std::string& candidate : candidates) {
                        if (!typed.empty() && candidate.rfind(typed, 0) != 0) continue;
                        if (ImGui::Selectable(candidate.c_str())) {
                            const TextEditor::Coordinates position = widget.GetCursorPosition();
                            widget.SetSelection(
                                TextEditor::Coordinates(position.mLine, replacementStart), position);
                            widget.InsertText(candidate);
                            showCompletions = false;
                        }
                        if (++shown >= 12) break;
                    }
                    if (shown == 0) ImGui::TextDisabled("No matching suggestions.");
                    ImGui::EndChild();
                }
                if (!scriptDiagnostic.empty()) {
                    ImGui::Separator();
                    ImGui::PushStyleColor(ImGuiCol_Text, scriptDiagnostic == "Syntax is valid."
                        ? ImVec4(0.35f, 0.78f, 0.53f, 1.0f)
                        : ImVec4(0.90f, 0.36f, 0.40f, 1.0f));
                    ImGui::TextWrapped("%s", scriptDiagnostic.c_str());
                    ImGui::PopStyleColor();
                    if (scriptDiagnosticLine > 0 && ImGui::SmallButton("Go to error line")) {
                        document->editor->Widget().SetCursorPosition(
                            TextEditor::Coordinates(scriptDiagnosticLine - 1, 0));
                    }
                }
                ImGui::EndChild();

                if (showApiReference) {
                    ImGui::SameLine(0.0f, 5.0f);
                    ImGui::BeginChild("LuaApiReference", ImVec2(0.0f, -1.0f), true);
                    ImGui::TextUnformatted("LUA API");
                    ImGui::TextDisabled("Callbacks: start() and update(dt)");
                    ImGui::Separator();
                    for (const EditorUI::LuaApiEntry& api : EditorUI::LuaCodeEditor::ApiReference()) {
                        ImGui::TextColored(ImGui::GetStyle().Colors[ImGuiCol_CheckMark],
                            "%s", api.signature.c_str());
                        ImGui::TextWrapped("%s", api.description.c_str());
                        ImGui::Spacing();
                    }
                    ImGui::Separator();
                    ImGui::TextDisabled("Input keys");
                    ImGui::TextWrapped("W/A/S/D, SPACE, SHIFT, CTRL, arrows, ENTER, ESCAPE");
                    ImGui::EndChild();
                }

                ImGui::BeginDisabled(isPlaying || document->objectId == 0);
                if (ImGui::Button("Apply to Scene")) {
                    syncScriptDocument(*document);
                    scriptWorkspace.MarkSaved(*document);
                    status = "Script source applied; save the scene to keep it";
                }
                ImGui::EndDisabled();
                if (document->filePath.empty()) {
                    ImGui::SameLine();
                    if (ImGui::Button("Save Scene")) {
                        saveScriptDocument(*document, false);
                    }
                }
                if (document->filePath.empty() && document->objectId != 0) {
                    ImGui::SameLine();
                    if (ImGui::Button("Save As File...")) {
                        std::snprintf(saveScriptAsPath, sizeof(saveScriptAsPath),
                            "Scripts/%s.lua", document->title.c_str());
                        ImGui::OpenPopup("Save Lua Script As");
                    }
                }
                ImGui::SameLine();
                if (document->filePath.empty() == false && m_scene.FindObject(m_selectedObjectId) != nullptr &&
                    ImGui::Button("Attach to Selected")) {
                    GameObject* target = m_scene.FindObject(m_selectedObjectId);
                    target->hasScript = true;
                    target->script.enabled = true;
                    target->script.source = document->editor->Widget().GetText();
                    const auto relative = document->filePath.lexically_relative(projectRoot);
                    target->script.sourcePath = relative.empty() ||
                        (relative.begin() != relative.end() && *relative.begin() == "..")
                        ? document->filePath.string() : relative.string();
                    document->objectId = target->id;
                    sceneDirty = true;
                    status = "Attached " + document->title + " to " + target->name;
                }
                ImGui::SameLine();
                if (ImGui::Button("Close Editor")) {
                    if (document->IsDirty()) {
                        pendingScriptCloseIndex = static_cast<int>(scriptWorkspace.ActiveIndex());
                        ImGui::OpenPopup("Unsaved Script Changes");
                    } else {
                        scriptEditorOpen = false;
                    }
                }
            }

            if (ImGui::BeginPopupModal("Save Lua Script As", nullptr,
                    ImGuiWindowFlags_AlwaysAutoResize)) {
                ImGui::TextWrapped("Save this script as a .lua file in the project.");
                ImGui::SetNextItemWidth(430.0f);
                ImGui::InputText("Path", saveScriptAsPath, IM_ARRAYSIZE(saveScriptAsPath));
                if (ImGui::Button("Save", ImVec2(100.0f, 0.0f))) {
                    if (EditorUI::LuaScriptDocument* active = scriptWorkspace.Active()) {
                        if (saveScriptDocument(*active, true)) ImGui::CloseCurrentPopup();
                    }
                }
                ImGui::SameLine();
                if (ImGui::Button("Cancel", ImVec2(100.0f, 0.0f))) ImGui::CloseCurrentPopup();
                ImGui::EndPopup();
            }

            if (ImGui::BeginPopupModal("Rename Lua Script", nullptr,
                    ImGuiWindowFlags_AlwaysAutoResize)) {
                ImGui::TextWrapped("Enter a new name without the .lua extension.");
                ImGui::SetNextItemWidth(260.0f);
                ImGui::InputText("Name", pendingRenameScriptName,
                    IM_ARRAYSIZE(pendingRenameScriptName));
                if (ImGui::Button("Rename", ImVec2(100.0f, 0.0f))) {
                    const std::string newName = pendingRenameScriptName;
                    if (!newName.empty()) {
                        if (!pendingRenameScriptPath.empty()) {
                            std::filesystem::path newPath =
                                pendingRenameScriptPath.parent_path() / (newName + ".lua");
                            std::error_code renameError;
                            if (!std::filesystem::exists(newPath, renameError) &&
                                !renameError) {
                                std::filesystem::rename(
                                    pendingRenameScriptPath, newPath, renameError);
                            }
                            if (renameError) {
                                status = "Lua script rename failed: " + renameError.message();
                            } else {
                                for (auto& document : scriptWorkspace.Documents()) {
                                    if (document == nullptr) continue;
                                    if (!document->filePath.empty() &&
                                        std::filesystem::weakly_canonical(document->filePath) ==
                                            std::filesystem::weakly_canonical(pendingRenameScriptPath)) {
                                        document->filePath = newPath;
                                        document->title = newName + ".lua";
                                    }
                                }
                                for (const GameObject& object : m_scene.GetObjects()) {
                                    if (object.hasScript && !object.script.sourcePath.empty()) {
                                        const std::filesystem::path objectPath =
                                            resolveScriptPath(object.script.sourcePath);
                                        if (objectPath ==
                                            std::filesystem::weakly_canonical(pendingRenameScriptPath)) {
                                            const std::filesystem::path relative =
                                                newPath.lexically_relative(projectRoot);
                                            if (GameObject* mutableObject =
                                                    m_scene.FindObject(object.id)) {
                                                mutableObject->script.sourcePath =
                                                    relative.empty() ||
                                                    (relative.begin() != relative.end() &&
                                                        *relative.begin() == "..")
                                                        ? newPath.string() : relative.string();
                                            }
                                        }
                                    }
                                }
                                sceneDirty = true;
                                status = "Renamed Lua script";
                            }
                        } else if (EditorUI::LuaScriptDocument* document =
                                       scriptWorkspace.Active()) {
                            document->title = newName + ".lua";
                            status = "Renamed scene Lua script";
                        }
                        pendingRenameScriptPath.clear();
                        ImGui::CloseCurrentPopup();
                    }
                }
                ImGui::SameLine();
                if (ImGui::Button("Cancel", ImVec2(100.0f, 0.0f))) {
                    pendingRenameScriptPath.clear();
                    ImGui::CloseCurrentPopup();
                }
                ImGui::EndPopup();
            }

            if (pendingScriptCloseIndex >= 0 &&
                ImGui::BeginPopupModal("Unsaved Script Changes", nullptr,
                    ImGuiWindowFlags_AlwaysAutoResize)) {
                ImGui::TextWrapped("Save changes before closing this script?");
                const std::size_t index = static_cast<std::size_t>(pendingScriptCloseIndex);
                if (ImGui::Button("Save and Close", ImVec2(130.0f, 0.0f))) {
                    scriptWorkspace.SetActiveIndex(index);
                    if (EditorUI::LuaScriptDocument* closing = scriptWorkspace.Active()) {
                        if (saveScriptDocument(*closing, closing->filePath.empty())) {
                            scriptWorkspace.Close(index);
                            pendingScriptCloseIndex = -1;
                            ImGui::CloseCurrentPopup();
                        }
                    }
                }
                ImGui::SameLine();
                if (ImGui::Button("Discard", ImVec2(100.0f, 0.0f))) {
                    scriptWorkspace.Close(index);
                    pendingScriptCloseIndex = -1;
                    ImGui::CloseCurrentPopup();
                }
                ImGui::SameLine();
                if (ImGui::Button("Cancel", ImVec2(100.0f, 0.0f))) {
                    pendingScriptCloseIndex = -1;
                    ImGui::CloseCurrentPopup();
                }
                ImGui::EndPopup();
            }
            ImGui::End();
        }

        if (refreshBrowser) {
            browserEntries.clear();
            std::error_code iteratorError;
            std::filesystem::directory_iterator iterator(
                browserDirectory, std::filesystem::directory_options::skip_permission_denied,
                iteratorError);
            const std::filesystem::directory_iterator end;
            while (!iteratorError && iterator != end) {
                std::error_code entryError;
                const bool isSymlink = iterator->is_symlink(entryError);
                if (!entryError && !isSymlink) {
                    const bool isDirectory = iterator->is_directory(entryError);
                    if (!entryError && (!isDirectory || !IsHiddenProjectFolder(iterator->path()))) {
                        browserEntries.push_back(*iterator);
                    }
                }
                iterator.increment(iteratorError);
            }
            if (iteratorError) {
                status = "Could not read folder: " + iteratorError.message();
            }
            std::sort(browserEntries.begin(), browserEntries.end(),
                [](const std::filesystem::directory_entry& lhs,
                   const std::filesystem::directory_entry& rhs) {
                    std::error_code lhsError;
                    std::error_code rhsError;
                    const bool lhsDirectory = lhs.is_directory(lhsError);
                    const bool rhsDirectory = rhs.is_directory(rhsError);
                    if (lhsDirectory != rhsDirectory) return lhsDirectory;
                    std::string lhsName = lhs.path().filename().string();
                    std::string rhsName = rhs.path().filename().string();
                    std::transform(lhsName.begin(), lhsName.end(), lhsName.begin(),
                        [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
                    std::transform(rhsName.begin(), rhsName.end(), rhsName.begin(),
                        [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
                    return lhsName < rhsName;
                });
            refreshBrowser = false;
        }

        // Bottom workspace panel redesigned in Phase 2 - old Content Browser disabled
        // if (showBottomPanel) {
        // ImGui::BeginChild("ContentBrowser", ImVec2(0, browserHeight - 30.0f), true);
        // ImGui::BeginChild("BottomPanelTabs", ImVec2(0.0f, 27.0f), false);
        // const char* bottomTabNames[] = {"Content Browser", "Console", "Output Log", "Problems"};
        // for (int tab = 0; tab < IM_ARRAYSIZE(bottomTabNames); ++tab) {
        //     if (tab > 0) ImGui::SameLine(0.0f, 3.0f);
        //     if (ImGui::Selectable(bottomTabNames[tab], bottomTab == tab,
        //             ImGuiSelectableFlags_None, ImVec2(112.0f, 24.0f))) {
        //         bottomTab = tab;
        //     }
        // }
        // ImGui::EndChild();
        // if (bottomTab == 0) {
        // DrawPanelHeading("PROJECT");
        // ImGui::SameLine();
        // if (ImGui::SmallButton("<") && browserHistoryIndex > 0) {
        //     --browserHistoryIndex;
        //     navigateBrowserTo(browserHistory[browserHistoryIndex], false);
        // }
        // if (ImGui::IsItemHovered()) ImGui::SetTooltip("Back");
        // ImGui::SameLine(0.0f, 2.0f);
        // if (ImGui::SmallButton(">") && browserHistoryIndex + 1 < browserHistory.size()) {
        //     ++browserHistoryIndex;
        //     navigateBrowserTo(browserHistory[browserHistoryIndex], false);
        // }
        // if (ImGui::IsItemHovered()) ImGui::SetTooltip("Forward");
        // ImGui::SameLine(0.0f, 2.0f);
        // if (ImGui::SmallButton("Up") && browserDirectory != projectRoot) {
        //     navigateBrowserTo(browserDirectory.parent_path(), true);
        // }
        // ImGui::SameLine();
        // ImGui::TextDisabled("%s", browserDirectory.lexically_relative(projectRoot).empty()
        //     ? "Project" : browserDirectory.lexically_relative(projectRoot).string().c_str());
        // ImGui::SameLine();
        // if (ImGui::SmallButton(assetGridView ? "List" : "Grid")) assetGridView = !assetGridView;
        // ImGui::SameLine(0.0f, 2.0f);
        // if (ImGui::SmallButton("Import...")) {
        //     importPath[0] = '\0';
        //     ImGui::OpenPopup("Import Asset");
        // }
        // ImGui::SameLine(0.0f, 2.0f);
        // if (ImGui::SmallButton("+ Lua Script")) createLuaScript(0, {});
        // ImGui::SameLine(0.0f, 2.0f);
        // if (IconSmallButton("##RefreshBrowser", Icon::Refresh)) refreshBrowser = true;
        // if (ImGui::IsItemHovered()) ImGui::SetTooltip("Refresh");
        // }
        ImGui::SameLine();
        if (ImGui::SmallButton("+ Folder")) {
            newFolderName[0] = '\0';
            ImGui::OpenPopup("Create Folder");
        }
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("New Folder");
        ImGui::SameLine();
        if (ImGui::SmallButton("\u00D7")) browserSearch[0] = '\0';
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Clear Search");

        ImGui::SetNextItemWidth(-1.0f);
        ImGui::InputTextWithHint("##ExplorerSearch", "\u2315 Search", browserSearch, IM_ARRAYSIZE(browserSearch));

        if (ImGui::BeginPopupModal("Import Asset", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextWrapped("Copy one asset file into the current project folder.");
            ImGui::SetNextItemWidth(420.0f);
            ImGui::InputTextWithHint("##ImportPath", "Source file path", importPath, IM_ARRAYSIZE(importPath));
            if (ImGui::Button("Import", ImVec2(110.0f, 0.0f))) {
                const std::filesystem::path source(importPath);
                std::error_code importError;
                if (source.empty() || !std::filesystem::is_regular_file(source, importError) || importError) {
                    status = "Import failed: choose an existing file.";
                } else {
                    const auto destination = browserDirectory / source.filename();
                    if (std::filesystem::equivalent(source, destination, importError) && !importError) {
                        status = "That file is already in this project folder.";
                    } else {
                        importError.clear();
                        const bool copied = std::filesystem::copy_file(source, destination,
                            std::filesystem::copy_options::none, importError);
                        if (copied) {
                            status = "Imported " + source.filename().string();
                            refreshBrowser = true;
                            ImGui::CloseCurrentPopup();
                        } else {
                            status = "Import failed: " + importError.message();
                        }
                    }
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Cancel", ImVec2(90.0f, 0.0f))) ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
        }

        if (ImGui::BeginPopup("Create Folder")) {
            ImGui::TextUnformatted("Create a folder here");
            ImGui::SetNextItemWidth(240.0f);
            ImGui::InputText("Name", newFolderName, IM_ARRAYSIZE(newFolderName));
            const std::string folderName = newFolderName;
            const bool validFolderName = !folderName.empty() &&
                std::filesystem::path(folderName).filename() == folderName &&
                folderName != "." && folderName != "..";
            if (!validFolderName) ImGui::BeginDisabled();
            if (ImGui::Button("Create", ImVec2(100, 0))) {
                std::error_code createError;
                if (std::filesystem::create_directory(browserDirectory / folderName, createError)) {
                    status = "Created folder " + folderName;
                    refreshBrowser = true;
                    ImGui::CloseCurrentPopup();
                } else {
                    status = createError ? "Could not create folder: " + createError.message()
                                         : "A folder or file with that name already exists.";
                }
            }
            if (!validFolderName) ImGui::EndDisabled();
            ImGui::SameLine();
            if (ImGui::Button("Cancel", ImVec2(100, 0))) ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
        }

        ImGui::Separator();
        ImGui::BeginChild("ExplorerTree", ImVec2(0, 0), false);

        std::string lowerBrowserSearch = browserSearch;
        std::transform(lowerBrowserSearch.begin(), lowerBrowserSearch.end(), lowerBrowserSearch.begin(),
            [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });

        const auto sortEntries = [](std::vector<std::filesystem::directory_entry>& entries) {
            std::sort(entries.begin(), entries.end(),
                [](const std::filesystem::directory_entry& lhs,
                   const std::filesystem::directory_entry& rhs) {
                    std::error_code lhsError;
                    std::error_code rhsError;
                    const bool lhsDirectory = lhs.is_directory(lhsError);
                    const bool rhsDirectory = rhs.is_directory(rhsError);
                    if (lhsDirectory != rhsDirectory) return lhsDirectory;
                    std::string lhsName = lhs.path().filename().string();
                    std::string rhsName = rhs.path().filename().string();
                    std::transform(lhsName.begin(), lhsName.end(), lhsName.begin(),
                        [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
                    std::transform(rhsName.begin(), rhsName.end(), rhsName.begin(),
                        [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
                    return lhsName < rhsName;
                });
        };

        const auto fileIcon = [](const std::filesystem::path& path) -> Icon {
            const std::string name = path.filename().string();
            std::string extension = path.extension().string();
            std::transform(extension.begin(), extension.end(), extension.begin(),
                [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
            if (name.ends_with(".scene.json")) return Icon::Scene;
            if (extension == ".lua") return Icon::Code;
            if (extension == ".cpp" || extension == ".h" || extension == ".hpp" ||
                extension == ".c" || extension == ".cs") return Icon::Code;
            if (extension == ".png" || extension == ".jpg" || extension == ".jpeg" ||
                extension == ".bmp" || extension == ".tga" || extension == ".hdr") return Icon::Image;
            if (extension == ".txt" || extension == ".md" || extension == ".log") return Icon::Document;
            return Icon::File;
        };

        if (assetGridView) {
            ImGui::SetNextItemWidth(190.0f);
            ImGui::SliderFloat("##AssetTileSize", &assetTileSize, 72.0f, 150.0f, "Tile %.0f");
            ImGui::BeginChild("AssetGrid", ImVec2(0.0f, 0.0f), false);
            const float gridWidth = std::max(1.0f, ImGui::GetContentRegionAvail().x);
            const int columns = std::max(1, static_cast<int>(gridWidth / (assetTileSize + 14.0f)));
            if (ImGui::BeginTable("AssetTiles", columns,
                    ImGuiTableFlags_SizingStretchSame | ImGuiTableFlags_NoPadInnerX)) {
                for (const std::filesystem::directory_entry& entry : browserEntries) {
                    std::error_code entryError;
                    const bool isDirectory = entry.is_directory(entryError);
                    if (entryError) continue;
                    const std::string name = entry.path().filename().string();
                    std::string lowerName = name;
                    std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(),
                        [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
                    if (!lowerBrowserSearch.empty() &&
                        lowerName.find(lowerBrowserSearch) == std::string::npos) continue;

                    ImGui::TableNextColumn();
                    ImGui::PushID(entry.path().string().c_str());
                    const bool selected = selectedBrowserEntry == entry.path();
                    if (selected) ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyle().Colors[ImGuiCol_HeaderActive]);
                    const Icon icon = isDirectory ? Icon::Folder : fileIcon(entry.path());
                    if (IconButton("##AssetTile", icon, ImVec2(assetTileSize, 56.0f))) {
                        selectedBrowserEntry = entry.path();
                    }
                    if (selected) ImGui::PopStyleColor();
                    if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s", entry.path().string().c_str());
                    if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left) && ImGui::IsItemHovered()) {
                        if (isDirectory) navigateBrowserTo(entry.path(), true);
                        else if (name.ends_with(".scene.json")) openScene(entry.path().string());
                        else if (entry.path().extension() == ".lua") openScriptFile(entry.path());
                    }
                    ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + assetTileSize);
                    ImGui::TextWrapped("%s", name.c_str());
                    ImGui::PopTextWrapPos();
                    ImGui::PopID();
                }
                ImGui::EndTable();
            }
            ImGui::EndChild();
        } else if (!lowerBrowserSearch.empty()) {
            std::function<void(const std::filesystem::path&)> searchTree;
            searchTree = [&](const std::filesystem::path& folder) {
                std::vector<std::filesystem::directory_entry> entries;
                std::error_code iteratorError;
                std::filesystem::directory_iterator iterator(folder,
                    std::filesystem::directory_options::skip_permission_denied, iteratorError);
                const std::filesystem::directory_iterator end;
                for (; !iteratorError && iterator != end; iterator.increment(iteratorError)) {
                    std::error_code entryError;
                    if (iterator->is_symlink(entryError) || entryError) continue;
                    const bool isDirectory = iterator->is_directory(entryError);
                    if (entryError) continue;
                    if (!isDirectory || !IsHiddenProjectFolder(iterator->path())) entries.push_back(*iterator);
                }
                sortEntries(entries);
                for (const std::filesystem::directory_entry& entry : entries) {
                    std::error_code entryError;
                    const bool isDirectory = entry.is_directory(entryError);
                    const std::string name = entry.path().filename().string();
                    std::string lowerName = name;
                    std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(),
                        [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
                    if (lowerName.find(lowerBrowserSearch) != std::string::npos) {
                        const Icon icon = isDirectory ? Icon::Folder : fileIcon(entry.path());
                        const ImGuiTreeNodeFlags leafFlags = ImGuiTreeNodeFlags_Leaf |
                            ImGuiTreeNodeFlags_NoTreePushOnOpen | ImGuiTreeNodeFlags_SpanFullWidth |
                            (selectedBrowserEntry == entry.path() ? ImGuiTreeNodeFlags_Selected : 0);
                        IconTreeNode(entry.path().string().c_str(), leafFlags, icon, name.c_str());
                        if (ImGui::IsItemClicked()) selectedBrowserEntry = entry.path();
                        if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left) && ImGui::IsItemHovered()) {
                            if (isDirectory) navigateBrowserTo(entry.path(), true);
                            else if (name.ends_with(".scene.json")) openScene(entry.path().string());
                            else if (entry.path().extension() == ".lua") openScriptFile(entry.path());
                        }
                        if (ImGui::BeginPopupContextItem(("ExplorerContext" + entry.path().string()).c_str())) {
                            selectedBrowserEntry = entry.path();
                            const bool canOpen = isDirectory || name.ends_with(".scene.json") ||
                                entry.path().extension() == ".lua";
                            if (ImGui::MenuItem("Open", nullptr, false, canOpen)) {
                                if (isDirectory) navigateBrowserTo(entry.path(), true);
                                else if (name.ends_with(".scene.json")) openScene(entry.path().string());
                                else if (entry.path().extension() == ".lua") openScriptFile(entry.path());
                            }
                            if (ImGui::MenuItem("Copy project path")) {
                                ImGui::SetClipboardText(entry.path().lexically_relative(projectRoot).string().c_str());
                                status = "Copied project-relative path";
                            }
                            ImGui::EndPopup();
                        }
                    }
                    if (isDirectory) searchTree(entry.path());
                }
            };
            searchTree(projectRoot);
        } else {
            std::function<void(const std::filesystem::path&)> drawExplorerFolder;
            drawExplorerFolder = [&](const std::filesystem::path& folder) {
                std::vector<std::filesystem::directory_entry> entries;
                std::error_code iteratorError;
                std::filesystem::directory_iterator iterator(folder,
                    std::filesystem::directory_options::skip_permission_denied, iteratorError);
                const std::filesystem::directory_iterator end;
                for (; !iteratorError && iterator != end; iterator.increment(iteratorError)) {
                    std::error_code entryError;
                    if (iterator->is_symlink(entryError) || entryError) continue;
                    const bool isDirectory = iterator->is_directory(entryError);
                    if (entryError) continue;
                    if (!isDirectory || !IsHiddenProjectFolder(iterator->path())) entries.push_back(*iterator);
                }
                sortEntries(entries);

                for (const std::filesystem::directory_entry& entry : entries) {
                    std::error_code entryError;
                    const bool isDirectory = entry.is_directory(entryError);
                    if (entryError) continue;
                    const std::string name = entry.path().filename().string();

                    if (isDirectory) {
                        std::vector<std::filesystem::directory_entry> children;
                        std::error_code childrenError;
                        std::filesystem::directory_iterator childIterator(entry.path(),
                            std::filesystem::directory_options::skip_permission_denied, childrenError);
                        const std::filesystem::directory_iterator childEnd;
                        for (; !childrenError && childIterator != childEnd; childIterator.increment(childrenError)) {
                            std::error_code childEntryError;
                            if (childIterator->is_symlink(childEntryError) || childEntryError) continue;
                            const bool childDirectory = childIterator->is_directory(childEntryError);
                            if (!childEntryError && (!childDirectory || !IsHiddenProjectFolder(childIterator->path())))
                                children.push_back(*childIterator);
                        }
                        const bool hasChildren = !children.empty();
                        ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_SpanFullWidth |
                            (entry.path() == browserDirectory ? ImGuiTreeNodeFlags_Selected : 0) |
                            (!hasChildren ? ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen : 0);
                        const bool open = IconTreeNode(entry.path().string().c_str(), flags,
                            Icon::Folder, name.c_str());
                        if (ImGui::IsItemClicked()) {
                            selectedBrowserEntry = entry.path();
                            navigateBrowserTo(entry.path(), true);
                        }
                        if (ImGui::IsItemHovered()) {
                            ImGui::SameLine();
                            ImGui::SetCursorPosX(ImGui::GetWindowWidth() - 28.0f);
                            if (ImGui::SmallButton(("+##FolderAdd" + entry.path().string()).c_str())) {
                                ImGui::OpenPopup(("FolderAddMenu" + entry.path().string()).c_str());
                            }
                            if (ImGui::IsItemHovered()) ImGui::SetTooltip("Add Lua script");
                        }
                        if (ImGui::BeginPopup(("FolderAddMenu" + entry.path().string()).c_str())) {
                            if (ImGui::MenuItem("Add Lua Script")) createLuaScript(0, entry.path());
                            ImGui::EndPopup();
                        }
                        if (open && hasChildren) {
                            drawExplorerFolder(entry.path());
                            ImGui::TreePop();
                        }
                        if (ImGui::BeginPopupContextItem(("ExplorerContext" + entry.path().string()).c_str())) {
                            selectedBrowserEntry = entry.path();
                            if (ImGui::MenuItem("Open Folder")) navigateBrowserTo(entry.path(), true);
                            if (ImGui::MenuItem("Copy project path")) {
                                ImGui::SetClipboardText(entry.path().lexically_relative(projectRoot).string().c_str());
                                status = "Copied project-relative path";
                            }
                            ImGui::EndPopup();
                        }
                    } else {
                        const Icon icon = fileIcon(entry.path());
                        ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_Leaf |
                            ImGuiTreeNodeFlags_NoTreePushOnOpen | ImGuiTreeNodeFlags_SpanFullWidth |
                            (selectedBrowserEntry == entry.path() ? ImGuiTreeNodeFlags_Selected : 0);
                        IconTreeNode(entry.path().string().c_str(), flags, icon, name.c_str());
                        if (ImGui::IsItemClicked()) selectedBrowserEntry = entry.path();
                        if (entry.path().extension() == ".lua" && ImGui::IsItemHovered()) {
                            ImGui::SameLine();
                            ImGui::SetCursorPosX(ImGui::GetWindowWidth() - 28.0f);
                            if (ImGui::SmallButton(("+##LuaFileAdd" + entry.path().string()).c_str())) {
                                ImGui::OpenPopup(("LuaFileAddMenu" + entry.path().string()).c_str());
                            }
                            if (ImGui::IsItemHovered()) ImGui::SetTooltip("Open or attach Lua script");
                        }
                        if (entry.path().extension() == ".lua" &&
                            ImGui::BeginPopup(("LuaFileAddMenu" + entry.path().string()).c_str())) {
                            if (ImGui::MenuItem("Open Script Editor")) openScriptFile(entry.path());
                            if (m_scene.FindObject(m_selectedObjectId) != nullptr &&
                                ImGui::MenuItem("Attach to Selected")) {
                                openScriptFile(entry.path());
                                if (EditorUI::LuaScriptDocument* document = scriptWorkspace.Active()) {
                                    GameObject* target = m_scene.FindObject(m_selectedObjectId);
                                    if (target != nullptr) {
                                        target->hasScript = true;
                                        target->script.enabled = true;
                                        target->script.source = document->editor->Widget().GetText();
                                        target->script.sourcePath =
                                            entry.path().lexically_relative(projectRoot).string();
                                        document->objectId = target->id;
                                        sceneDirty = true;
                                        status = "Attached " + name + " to " + target->name;
                                    }
                                }
                            }
                            ImGui::EndPopup();
                        }
                        if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left) && ImGui::IsItemHovered()) {
                            if (name.ends_with(".scene.json")) openScene(entry.path().string());
                            else if (entry.path().extension() == ".lua") openScriptFile(entry.path());
                        }
                        if (ImGui::BeginPopupContextItem(("ExplorerContext" + entry.path().string()).c_str())) {
                            selectedBrowserEntry = entry.path();
                            const bool canOpen = name.ends_with(".scene.json") ||
                                entry.path().extension() == ".lua";
                            if (ImGui::MenuItem("Open", nullptr, false, canOpen)) {
                                if (name.ends_with(".scene.json")) openScene(entry.path().string());
                                else if (entry.path().extension() == ".lua") openScriptFile(entry.path());
                            }
                            if (ImGui::MenuItem("Copy project path")) {
                                ImGui::SetClipboardText(entry.path().lexically_relative(projectRoot).string().c_str());
                                status = "Copied project-relative path";
                            }
                            ImGui::EndPopup();
                        }
                    }
                }
            };

            const bool workspaceOpen = IconTreeNode("##WorkspaceRoot", ImGuiTreeNodeFlags_DefaultOpen |
                ImGuiTreeNodeFlags_SpanFullWidth, Icon::Folder, "Workspace");
            if (ImGui::IsItemClicked()) navigateBrowserTo(projectRoot, true);
            if (ImGui::IsItemHovered()) {
                ImGui::SameLine();
                ImGui::SetCursorPosX(ImGui::GetWindowWidth() - 28.0f);
                if (ImGui::SmallButton("+##WorkspaceRoot")) {
                    ImGui::OpenPopup("WorkspaceRootAdd");
                }
                if (ImGui::IsItemHovered()) ImGui::SetTooltip("Add Lua script");
            }
            if (ImGui::BeginPopup("WorkspaceRootAdd")) {
                if (ImGui::MenuItem("Add Lua Script")) createLuaScript(0, projectRoot / "Scripts");
                ImGui::EndPopup();
            }
            if (workspaceOpen) {
                drawExplorerFolder(projectRoot);
                ImGui::TreePop();
            }
        }
        ImGui::EndChild();
        } else {
            const char* panelTitle = bottomTab == 1 ? "CONSOLE" :
                bottomTab == 2 ? "OUTPUT LOG" : "PROBLEMS";
            DrawPanelHeading(panelTitle);
            ImGui::SameLine();
            if (ImGui::SmallButton("Clear")) editorLogs.clear();
            ImGui::SameLine();
            ImGui::SetNextItemWidth(220.0f);
            ImGui::InputTextWithHint("##LogSearch", "Filter messages", logSearch, IM_ARRAYSIZE(logSearch));
            ImGui::BeginChild("EditorLogList", ImVec2(0.0f, 0.0f), false);
            std::string lowerLogSearch = logSearch;
            std::transform(lowerLogSearch.begin(), lowerLogSearch.end(), lowerLogSearch.begin(),
                [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
            bool anyLog = false;
            for (const std::string& entry : editorLogs) {
                std::string lowerEntry = entry;
                std::transform(lowerEntry.begin(), lowerEntry.end(), lowerEntry.begin(),
                    [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
                const bool isError = lowerEntry.find("failed") != std::string::npos ||
                    lowerEntry.find("error") != std::string::npos;
                if (bottomTab == 3 && !isError) continue;
                if (!lowerLogSearch.empty() && lowerEntry.find(lowerLogSearch) == std::string::npos) continue;
                anyLog = true;
                ImGui::PushStyleColor(ImGuiCol_Text, isError ?
                    ImVec4(0.88f, 0.35f, 0.40f, 1.0f) : ImGui::GetStyle().Colors[ImGuiCol_Text]);
                ImGui::BulletText("%s", entry.c_str());
                ImGui::PopStyleColor();
            }
            if (!anyLog) {
                ImGui::TextDisabled(bottomTab == 3 ?
                    "No editor problems recorded." : "No messages yet.");
            }
            ImGui::EndChild();
        }
        ImGui::EndChild();
        }

        ImGui::BeginChild("StatusBar", ImVec2(0, 28.0f), true);
        IconImage(Icon::Empty, ImGui::GetFontSize(), IM_COL32(82, 191, 232, 255));
        ImGui::SameLine();
        ImGui::Text("%s", status.c_str());
        if (sceneDirty) {
            ImGui::SameLine();
            ImGui::TextColored(ImVec4(1.0f, 0.71f, 0.28f, 1.0f), "● Unsaved changes");
        }
        ImGui::SameLine();
        ImGui::SetCursorPosX(std::max(ImGui::GetCursorPosX() + 8.0f,
            ImGui::GetWindowWidth() - 150.0f));
        ImGui::TextDisabled("GAME ENGINE  |  EDITOR");
        ImGui::EndChild();
        ImGui::End();
        rlImGuiEnd();

        EndDrawing();

        const bool preferencesChanged =
            !EditorUI::PreferencesEqual(editorPreferences, lastSavedPreferences);
        if (preferencesChanged) {
            if (!preferencesDirty ||
                !EditorUI::PreferencesEqual(editorPreferences, lastObservedPreferences)) {
                preferencesChangedAt = GetTime();
            }
            preferencesDirty = true;
        } else {
            preferencesDirty = false;
        }
        lastObservedPreferences = editorPreferences;

        const bool shuttingDown = exitRequested || WindowShouldClose();
        if (preferencesDirty &&
            (shuttingDown || GetTime() - preferencesChangedAt >= 0.75) &&
            (shuttingDown || GetTime() - lastPreferencesSaveAttempt >= 1.0)) {
            saveEditorPreferences(false);
        }
    }

    stopPlayMode();
    if (trackingRightClick) EnableCursor();
    UnloadRenderTexture(viewportTexture);
}

void Application::DrawFrame() {}

}