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
#include <optional>

namespace Engine {
namespace EditorUI {

// --- Actor types for the Place Actors panel ---

enum class ActorType {
    Empty,
    Cube,
    Sphere,
    PlayerStart,
    TriggerBox,
    TriggerSphere,
    DirectionalLight,
    PointLight,
    SpotLight,
    Camera,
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
    bool isCamera = false;
};

// --- Content Browser asset entry ---

enum class AssetType {
    Scene,
    Script,
    Material,
    Mesh,
    Texture,
    Audio,
    Folder
};

struct ContentBrowserEntry {
    AssetType type;
    std::string name;
    std::string path;
    bool isSelected = false;
    bool isFolder = false;
};

// --- Application reference ---

Application& m_app;

// --- Selected object ID ---

int m_selectedObjectId = -1;

// --- Output Log entry ---

struct LogEntry {
    std::string message;
    std::string time;
    enum class Type { Log, Warning, Error, Success } type = Type::Log;
};

// --- Selection mode ---

enum class SelectionMode {
    Object,
    Move,
    Rotate,
    Scale
};

// --- Toolbar button state ---

enum class ToolbarButton {
    Save,
    Undo,
    Redo,
    CreateObject,
    SelectionMode,
    Move,
    Rotate,
    Scale,
    LocalWorld,
    GridSnap,
    RotationSnap,
    Play,
    Pause,
    Stop,
    ViewOptions,
    Count
};

struct ToolbarButtonState {
    bool pressed = false;
    bool toggle = false;  // for play/pause/toggle buttons
    bool enabled = true;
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
    Cut,
    Copy,
    Paste,
    Duplicate,
    Delete,
    Preferences,
    CreateEmpty,
    CreateCube,
    CreateSphere,
    CreatePlane,
    CreateCamera,
    CreateDirectionalLight,
    CreatePointLight,
    CreateSpotLight,
    ViewportSettings,
    WorldOutliner,
    Inspector,
    ContentBrowser,
    Console,
    OutputLog,
    ScriptEditor,
    SaveLayout,
    ResetLayout,
    ToolsScriptEditor,
    ToolsAssetBrowser,
    ToolsSceneDiagnostics,
    ToolsRenderingSettings,
    ToolsPerformanceMonitor,
    HelpContents,
    HelpAbout,
    HelpDocumentation
};

// --- Viewport overlay modes ---

enum class ViewportOverlay {
    None,
    Grid,
    Axes,
    Gizmo,
    SelectedOutline,
    Coordinates,
    CameraInfo,
    RenderMode,
    GridSnapState
};

// --- Transform gizmo handle types ---

enum class GizmoHandleType {
    None,
    TranslationX,
    TranslationY,
    TranslationZ,
    RotationX,
    RotationY,
    RotationZ,
    ScaleX,
    ScaleY,
    ScaleZ,
    ScaleXY,
    ScaleYZ,
    ScaleXZ
};

// --- Object selection raycast result ---

struct RaycastResult {
    bool hit = false;
    std::uint64_t objectId = 0;
    Vector3 hitPoint;
    Vector3 normal;
    float distance = 0.0f;
};

// --- Scene object selection state ---

struct ObjectSelectionState {
    std::uint64_t selectedObjectId = 0;
    bool snapEnabled = true;
    float snapDistance = 0.5f;
    ViewportOverlay activeOverlay = ViewportOverlay::None;
    GizmoHandleType activeGizmo = GizmoHandleType::None;
    bool showGrid = true;
    bool showAxes = true;
    bool showCoordinates = false;
    bool showRenderMode = true;
};

// Selection state type alias

using SelectionState = ObjectSelectionState;

// ------------------------------------------------------------
// Main Editor Class ---
// ------------------------------------------------------------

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

    // Raycasting for object selection
    RaycastResult ComputeScreenRaycast(int mouseX, int mouseY);
    std::optional<std::uint64_t> FindObjectAtMouse(int mouseX, int mouseY);
    void UpdateSelectionState();
    ObjectSelectionState GetSelectionState() const { return m_selectionState; }

    // Search state
    std::string m_placeActorSearchString;
    std::string m_outlinerSearchString;
    std::string m_detailsSearchString;
    std::string m_contentBrowserSearchString;

    // Actor spawning
    bool m_pendingSpawn = false;
    PlaceActorPayload m_pendingSpawnPayload;

private:
    // --- UI State ---

    bool m_showOutliner = true;
    bool m_showDetails = true;
    bool m_showContentBrowser = true;
    bool m_showPlaceActors = true;
    bool m_showLuaScriptEditor = true;
    bool m_showConsole = true;
    bool m_viewportFocused = false;

    // Gizmo visibility
    bool m_showGizmo = true;

    // Selection mode
    SelectionMode m_selectionMode = SelectionMode::Object;

    // Selection state
    ObjectSelectionState m_selectionState;

    // Viewport camera
    Camera3D m_viewportCamera;

    // Grid settings
    bool m_showGrid = true;
    bool m_showAxes = true;
    float m_gridSize = 50.0f;
    float m_gridScale = 1.0f;

    // Actor library
    std::vector<ActorEntry> m_actorLibrary;

    // Content browser state
    std::vector<ContentBrowserEntry> m_contentBrowserAssets;
    int m_contentBrowserViewMode = 0;  // 0 = list, 1 = grid
    std::string m_contentBrowserSearchString;
    std::filesystem::path m_contentBrowserRootPath;

    // Outliner state
    std::vector<OutlinerActor> m_outlinerActors;
    std::uint64_t m_nextOutlinerId = 1;

    // Lua script editor state
    bool m_scriptNeedsRefresh = true;

    // Persistence
    struct PanelLayout {
        float placeActorWidth = 240.0f;
        float outlinerWidth = 280.0f;
        float detailsWidth = 280.0f;
        float viewportWidthPercent = 0.60f;
        bool placeActorCollapsed = false;
        bool outlinerCollapsed = false;
        bool detailsCollapsed = false;
    } m_panelLayout;

    // Undo/Redo command history (simplified)
    struct UndoCommand {
        enum class Type { Create, Delete, Move, Rotate, Scale, Rename };
        Type type;
        std::uint64_t objectId;
        std::string name;
        Transform transform;
        int frameIndex = 0;
    };
    std::vector<UndoCommand> m_undoHistory;
    int m_undoIndex = -1;

    // --- Log entries ---
    std::vector<LogEntry> m_logEntries;

    // --- Play mode state ---

    bool m_isPlaying = false;
    bool m_isPaused = false;
    bool m_unsavedChanges = false;

    // --- Viewport overlay ---

    ViewportOverlay m_viewportOverlay = ViewportOverlay::None;

    // --- Output log visibility ---

    bool m_showOutputLog = true;

    // --- Coordinates visibility ---

    bool m_showCoordinates = true;

    // --- Camera info visibility ---

    bool m_showCameraInfo = true;

    // --- Lit visibility ---

    bool m_viewportShowLit = true;

    // --- Grid visibility ---

    bool m_viewportShowGrid = true;

    // --- Place actor mode ---

    bool m_placeActorMode = false;
    ActorType m_placeActorType = ActorType::Empty;
    Vector3 m_placeActorPosition = {0.0f, 0.0f, 0.0f};
};

// ------------------------------------------------------------
// Inline helper declarations (move to .cpp as needed)
// ------------------------------------------------------------

inline std::string ObjectTypeName(ActorType type) {
    switch (type) {
        case ActorType::Empty: return "Empty";
        case ActorType::Cube: return "Cube";
        case ActorType::Sphere: return "Sphere";
        case ActorType::PlayerStart: return "Player Start";
        case ActorType::TriggerBox: return "Trigger Box";
        case ActorType::TriggerSphere: return "Trigger Sphere";
        case ActorType::DirectionalLight: return "Directional Light";
        case ActorType::PointLight: return "Point Light";
        case ActorType::SpotLight: return "Spot Light";
        case ActorType::Camera: return "Camera";
        case ActorType::Ramp: return "Ramp";
        case ActorType::Platform: return "Platform";
        case ActorType::CubeObstacle: return "Cube Obstacle";
        default: return "Unknown";
    }
}

inline ActorType StringToActorType(const std::string& name) {
    if (name == "Cube") return ActorType::Cube;
    if (name == "Sphere") return ActorType::Sphere;
    if (name == "Player Start") return ActorType::PlayerStart;
    if (name == "Trigger Box") return ActorType::TriggerBox;
    if (name == "Trigger Sphere") return ActorType::TriggerSphere;
    if (name == "Directional Light") return ActorType::DirectionalLight;
    if (name == "Point Light") return ActorType::PointLight;
    if (name == "Spot Light") return ActorType::SpotLight;
    if (name == "Camera") return ActorType::Camera;
    if (name == "Ramp") return ActorType::Ramp;
    if (name == "Platform") return ActorType::Platform;
    if (name == "Cube Obstacle") return ActorType::CubeObstacle;
    return ActorType::Empty;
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

// ============================================================
// Actor library initialization
// ============================================================

std::vector<ActorEntry>& GetActorLibrary();

// ============================================================
// Actor library initialization
// ============================================================

void InitializeActorLibrary();

// ============================================================
// Content browser asset population
// ============================================================

void PopulateContentBrowser();

// ============================================================
// End namespace
// ============================================================

} // namespace EditorUI
} // namespace Engine