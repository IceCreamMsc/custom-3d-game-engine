#pragma once

#include "Engine/Core/Application.h"
#include "Engine/Scene/Scene.h"
#include "Engine/Serialization/SceneSerializer.h"
#include "Engine/Scripting/ScriptRuntime.h"
#include "Engine/EditorUI/EditorTheme.h"
#include "Engine/EditorUI/LuaCodeEditor.h"
#include <filesystem>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <algorithm>

namespace Engine {
namespace EditorUI {

// --- Actor types for the Place Actors panel ---

enum class ActorType {
    Empty,
    Cube,
    Sphere,
    PointLight,
    DirectionalLight,
    PlayerStart,
    TriggerBox,
    TriggerSphere,
    Ramp,
    Platform,
    CubeObstacle,
    Count
};

struct ActorEntry {
    ActorType type;
    std::string name;
    std::string icon;  // icon identifier
    bool isDraggable = false;
};

// --- Place Actor payload for drag-and-drop into viewport ---

struct PlaceActorPayload {
    ActorType type;
    std::string name;
    Vector3 spawnPosition;  // default: origin
};

// --- Outliner actor entry ---

struct OutlinerActor {
    std::uint64_t id;
    std::string name;
    ActorType type;
    bool isSelected = false;
    bool isVisible = true;
    bool hasCollider = false;
    bool hasMeshRenderer = false;
    bool hasScript = false;
    bool isPlaying = false;
};

// --- Content Browser asset entry ---

enum class AssetType {
    Blueprint,
    Map,
    Material,
    Mesh,
    Texture
};

struct ContentBrowserEntry {
    AssetType type;
    std::string name;
    std::string path;
    bool isSelected = false;
};

// --- Output Log entry ---

struct LogEntry {
    std::string message;
    std::string time;
    enum class Type { Log, Warning, Error, Success } type = Type::Log;
};

// --- Toolbar button state ---

enum class ToolbarButton {
    Save,
    SelectionMode,
    AddActor,
    Blueprint,
    Play,
    Pause,
    Stop,
    Count
};

struct ToolbarButtonState {
    bool pressed = false;
    bool toggle = false;  // for play/pause/toggle buttons
};

// --- Menu IDs ---

enum class MenuId {
    FileNew,
    FileOpen,
    FileSave,
    FileSaveAs,
    FileExit,
    EditUndo,
    EditRedo,
    WindowOutliner,
    WindowDetails,
    WindowContentBrowser,
    ToolsPlaceActors,
    ToolsBlueprint,
    BuildSelected,
    BuildAll,
    PlatformsPC,
    PlatformsConsole,
    SelectNone,
    SelectAll,
    ActorSpawn,
    ActorDelete,
    ActorProperties,
    HelpContents,
    HelpAbout
};

// --- Main Editor Class ---

class Editor {
public:
    Editor(Application& app);
    ~Editor();

    // Main draw function - called each frame
    void Draw();

    // Input handling
    void HandleInput(const std::string& key, bool pressed);

    // Scene management
    void OnSceneClick(std::uint64_t objectId);
    void OnActorSelect(std::uint64_t actorId, bool selected);
    void OnScriptPlay();
    void OnScriptPause();
    void OnScriptStop();

    // Serialization
    void SaveScene(const std::filesystem::path& path);
    void LoadScene(const std::filesystem::path& path);

    // Lua scripting
    void OnScriptStart();
    void OnScriptUpdate(float deltaTime);

private:
    // --- UI State ---

    bool m_showOutliner = true;
    bool m_showDetails = true;
    bool m_showContentBrowser = true;
    bool m_showViewport = true;
    bool m_isPlaying = false;
    bool m_isPaused = false;
    bool m_isSceneDirty = false;

    // --- Toolbar state ---

    ToolbarButtonState m_toolbarButtons[static_cast<int>(ToolbarButton::Count)];
    bool m_selectionMode = false;  // true = place actors mode

    // --- Place Actors panel ---

    std::string m_placeActorSearchString;
    bool m_placeActorSearchFocus = false;
    std::vector<ActorEntry> m_actorEntries;
    std::vector<PlaceActorPayload> m_pendingSpawns;

    // --- World Outliner ---

    std::vector<OutlinerActor> m_outlinerActors;
    std::unordered_map<std::uint64_t, int> m_actorFolderLevel;  // id -> depth
    bool m_outlinerSearchFocus = false;
    std::string m_outlinerSearchString;

    // --- Details panel ---

    bool m_detailsSearchFocus = false;
    std::string m_detailsSearchString;
    OutlinerActor* m_selectedOutlinerActor = nullptr;
    std::string m_detailsName;
    Vector3 m_detailsPosition;
    Vector3 m_detailsRotation;
    Vector3 m_detailsScale;
    bool m_detailsHasCollider = false;
    ColliderComponent m_detailsCollider;
    bool m_detailsHasMeshRenderer = false;
    MeshRendererComponent m_detailsMeshRenderer;
    bool m_detailsHasLight = false;
    LightComponent m_detailsLight;
    bool m_detailsHasScript = false;
    ScriptComponent m_detailsScript;

    // --- Content Browser ---

    bool m_contentBrowserFocus = false;
    std::string m_contentBrowserSearchString;
    std::vector<ContentBrowserEntry> m_contentBrowserAssets;
    ContentBrowserEntry m_selectedContentBrowserEntry;

    // --- Output Log ---

    std::vector<LogEntry> m_outputLog;
    std::string m_consoleInput;
    bool m_consoleFocus = false;

    // --- Viewport state ---

    Camera3D m_viewportCamera;
    bool m_viewportCameraFixed = false;
    Vector2 m_viewportMousePos;
    Vector2 m_viewportMouseDelta;
    int m_viewportGizmoMode = 0;  // 0=Translate, 1=Rotate, 2=Scale
    float m_viewportGizmoSize = 1.0f;
    bool m_viewportSnapEnabled = true;
    float m_viewportGridSize = 1.0f;
    bool m_viewportShowGrid = true;

    // --- Actor library for Place Actors panel ---

    void InitializeActorLibrary();
    void DrawActorEntry(const ActorEntry& entry, int index);
    bool IsActorInSearch(const ActorEntry& entry) const;

    // --- Outliner ---

    void RefreshOutliner();
    void DrawOutlinerActor(OutlinerActor& actor, int index);
    void DrawOutlinerFolder(const std::string& name, const std::vector<std::uint64_t>& ids, int depth);

    // --- Details panel ---

    void DrawDetailsPanel();
    void UpdateDetailsFromActor(OutlinerActor& actor);

    // --- Content Browser ---

    void RefreshContentBrowser();
    void DrawContentBrowserEntry(const ContentBrowserEntry& entry, int index);

    // --- Output Log ---

    void AddLog(const std::string& message, LogEntry::Type type = LogEntry::Type::Log);
    void DrawOutputLog();

    // --- Viewport ---

    void DrawViewport();
    void DrawViewportGrid();
    void DrawViewportGizmo();
    void HandleViewportInput(int x, int y, bool pressed);
    void UpdateViewportCamera(float deltaTime);

    // --- Toolbar ---

    void DrawToolbar();
    void OnToolbarButton(ToolbarButton button);

    // --- Menu bar ---

    void DrawMenuBar();
    void OnMenuSelected(MenuId id);

    // --- Actor management ---

    std::uint64_t SpawnActor(ActorType type, const std::string& name, const Vector3& position);
    void RemoveActor(std::uint64_t id);
    GameObject* FindActorById(std::uint64_t id);

    // --- Content management ---

    void PopulateContentBrowser();
};

// ============================================================
// Actor entry definitions (Place Actors panel)
// ============================================================

inline const std::vector<ActorEntry> GetActorLibrary() {
    static const std::vector<ActorEntry> library = []() {
        std::vector<ActorEntry> entries;

        // Empty actor (placeholder)
        entries.push_back({ ActorType::Empty, "Empty", "empty", true });

        // Cube
        entries.push_back({ ActorType::Cube, "Cube", "cube", true });

        // Sphere
        entries.push_back({ ActorType::Sphere, "Sphere", "sphere", true });

        // Point Light
        entries.push_back({ ActorType::PointLight, "Point Light", "light", true });

        // Directional Light
        entries.push_back({ ActorType::DirectionalLight, "Directional Light", "sun", true });

        // Player Start
        entries.push_back({ ActorType::PlayerStart, "Player Start", "player_start", true });

        // Trigger Box
        entries.push_back({ ActorType::TriggerBox, "Trigger Box", "trigger_box", true });

        // Trigger Sphere
        entries.push_back({ ActorType::TriggerSphere, "Trigger Sphere", "trigger_sphere", true });

        // Ramp
        entries.push_back({ ActorType::Empty, "Ramp", "ramp", true });

        // Platform
        entries.push_back({ ActorType::Empty, "Platform", "platform", true });

        // Cube obstacle
        entries.push_back({ ActorType::Cube, "Cube (Obstacle)", "cube_obstacle", true });

        return entries;
    }();
    return library;
}

// ============================================================
// Content Browser library
// ============================================================

inline const std::vector<ContentBrowserEntry> GetInitialContentBrowserAssets() {
    static const std::vector<ContentBrowserEntry> assets = []() {
        std::vector<ContentBrowserEntry> entries;

        entries.push_back({ AssetType::Blueprint, "BP_Player", "Blueprints/BP_Player.uasset" });
        entries.push_back({ AssetType::Map, "GM_StartMap", "Maps/GM_StartMap.uasset" });
        entries.push_back({ AssetType::Material, "M_Default", "Materials/M_Default.uasset" });
        entries.push_back({ AssetType::Mesh, "SM_Cube", "Meshes/SM_Cube.uasset" });
        entries.push_back({ AssetType::Texture, "White", "Textures/White.uasset" });
        entries.push_back({ AssetType::Material, "M_Grid", "Materials/M_Grid.uasset" });
        entries.push_back({ AssetType::Mesh, "SM_Sphere", "Meshes/SM_Sphere.uasset" });
        entries.push_back({ AssetType::Texture, "Checker", "Textures/Checker.uasset" });

        return entries;
    }();
    return assets;
}

// ============================================================
// Log entry helpers
// ============================================================

inline std::string GetLogTime() {
    auto now = std::chrono::system_clock::now();
    auto time_t_now = std::chrono::system_clock::to_time_t(now);
    char buf[64];
    std::strftime(buf, sizeof(buf), "%H:%M:%S", std::localtime(&time_t_now));
    return std::string(buf);
}

} // namespace EditorUI
} // namespace Engine