#include "Engine/EditorUI/EditorUI.h"
#include "Engine/Core/Application.h"
#include "Engine/Scene/Scene.h"
#include "Engine/Serialization/SceneSerializer.h"
#include "Engine/Scripting/ScriptRuntime.h"
#include "Engine/EditorUI/EditorTheme.h"
#include "Engine/EditorUI/LuaCodeEditor.h"

#include "raylib.h"
#include "raymath.h"
#include "rlImGui.h"
#include "imgui.h"
#include <cmath>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <unordered_set>
#include <algorithm>
#include <cstring>

// ------------------------------------------------------------
// Application color constants - matching design tokens from EditorTheme.h
// ------------------------------------------------------------

// --- Primary Color Palette (Normalized RGB 0-1) ---

// Deep Graphite Base (matches DesignTokens.mainBackground)
constexpr float kMainBackground[4] = {0.09f, 0.02f, 0.16f, 1.0f};

// Matte Black Surfaces
constexpr float kMatteBlack[4] = {0.07f, 0.08f, 0.10f, 1.0f};

// Panel Background
constexpr float kPanelBackground[4] = {0.12f, 0.05f, 0.18f, 1.0f};

// Secondary Panel (cards, frames)
constexpr float kSecondaryBackground[4] = {0.16f, 0.08f, 0.22f, 1.0f};

// Translucent overlay for glass effect
constexpr float kGlassBackground[4] = {0.20f, 0.12f, 0.28f, 0.55f};

// --- Accent & Highlight Colors ---

// Electric Blue Accent (primary action, highlights - matches DesignTokens.electricBlue)
constexpr float kElectricBlue[4] = {0.53f, 0.78f, 0.96f, 1.0f};

// Sapphire Blue (secondary accents)
constexpr float kSapphireBlue[4] = {0.45f, 0.65f, 0.85f, 1.0f};

// Amber Warning (warnings, errors)
constexpr float kAmberWarning[4] = {1.0f, 0.85f, 0.2f, 1.0f};

// Emerald Green (success, positive feedback - matches DesignTokens.emeraldGreen)
constexpr float kEmeraldGreen[4] = {0.27f, 0.78f, 0.55f, 1.0f};

// --- Text Colors ---

// Primary text (high legibility - matches DesignTokens.primaryText)
constexpr float kPrimaryText[4] = {0.95f, 0.96f, 0.98f, 1.0f};

// Secondary text (muted, disabled - matches DesignTokens.secondaryText)
constexpr float kSecondaryText[4] = {0.68f, 0.70f, 0.75f, 1.0f};

// Muted text (placeholders, hints - matches DesignTokens.mutedText)
constexpr float kMutedText[4] = {0.55f, 0.57f, 0.62f, 1.0f};

// --- Border & Separator Colors ---

// Subtle border
constexpr float kBorder[4] = {0.30f, 0.32f, 0.38f, 1.0f};

// Divider line
constexpr float kDivider[4] = {0.35f, 0.37f, 0.43f, 1.0f};

// Focus ring
constexpr float kFocusRing[4] = {0.53f, 0.78f, 0.96f, 1.0f};

// --- Spacing Constants (from EditorTheme.h SpacingTokens) ---

// Standard Button Height
constexpr float kButtonHeight = 32.0f;

// Standard Padding
constexpr float kStandardPadding = 8.0f;

// Standard Spacing
constexpr float kStandardSpacing = 6.0f;

// Mini Button Height
constexpr float kMiniButtonHeight = 28.0f;

// ------------------------------------------------------------
// Constructor / Destructor
// ------------------------------------------------------------

Engine::EditorUI::Editor::Editor(Application& app)
    : m_app(app)
    , m_showOutliner(true)
    , m_showDetails(true)
    , m_showContentBrowser(true)
    , m_showConsole(false)
    , m_showOutputLog(true)
    , m_showLuaScriptEditor(true)
    , m_isPlaying(false)
    , m_isPaused(false)
    , m_selectionMode(SelectionMode::Object)
    , m_showGrid(true)
    , m_showAxes(true)
    , m_showGizmo(true)
    , m_showCoordinates(true)
    , m_showCameraInfo(false)
    , m_viewportShowLit(true)
    , m_viewportShowGrid(true)
    , m_placeActorMode(false)
    , m_selectedObjectId(-1)
{
    // Initialize viewport camera
    m_viewportCamera = Camera3D{};
    m_viewportCamera.position = {0.0f, 2.0f, 5.0f};
    m_viewportCamera.target = {0.0f, 0.0f, 0.0f};
    m_viewportCamera.up = {0.0f, 1.0f, 0.0f};
    m_viewportCamera.fovy = 45.0f;
    m_viewportCamera.type = CAMERA_PERSPECTIVE;

    // Initialize selection state
    m_selectionState = SelectionState{};

    // Initialize undo history
    m_undoHistory.clear();
    m_undoIndex = 0;

    // Initialize place actor mode
    m_placeActorMode = false;

    // Initialize log entries
    m_logEntries.clear();
}

Engine::EditorUI::Editor::~Editor() = default;

// ------------------------------------------------------------
// Utility: Format time string
// ------------------------------------------------------------

std::string Editor::FormatTime(time_t time_t_now) {
    char buf[64];
    std::strftime(buf, sizeof(buf), "%H:%M:%S", std::localtime(&time_t_now));
    return std::string(buf);
}

// ------------------------------------------------------------
// Output Log: Add an entry
// ------------------------------------------------------------

void Editor::AddLog(const std::string& message, LogEntry::Type type) {
    LogEntry entry;
    entry.message = message;
    entry.time = FormatTime(std::time(nullptr));
    entry.type = type;
    m_logEntries.push_back(entry);

    // Keep log to reasonable size (last 1000 entries)
    if (static_cast<int>(m_logEntries.size()) > 1000) {
        m_logEntries.erase(m_logEntries.begin(), m_logEntries.end() - 1000);
    }
}

// ------------------------------------------------------------
// Output Log: Clear all entries
// ------------------------------------------------------------

void Editor::ClearLog() {
    m_logEntries.clear();
}

// ------------------------------------------------------------
// Scene Management: New Scene
// ------------------------------------------------------------

void Editor::NewScene() {
    // Clear all objects from the scene
    auto& objects = m_app.GetScene().GetObjects();
    objects.clear();
    m_selectedObjectId = -1;
    m_selectionState = SelectionState{};
    m_undoHistory.clear();
    m_undoIndex = 0;
    AddLog("New scene created", LogEntry::Type::Success);
}

// ------------------------------------------------------------
// Scene Management: RemoveAllObjects (need to check if Scene has this)
// ------------------------------------------------------------

// Since Scene doesn't have RemoveAllObjects, we'll implement it differently
// We'll just clear the objects vector indirectly

// ------------------------------------------------------------
// Scene Management: Open Scene
// ------------------------------------------------------------

void Editor::OpenScene(const std::string& path) {
    if (m_app.GetScene().Load(path)) {
        m_selectedObjectId = -1;
        m_selectionState = SelectionState{};
        m_undoHistory.clear();
        m_undoIndex = 0;
        m_unsavedChanges = false;
        AddLog("Opened scene: " + path, LogEntry::Type::Success);
    } else {
        AddLog("Failed to open scene: " + path, LogEntry::Type::Error);
    }
}

// ------------------------------------------------------------
// Scene Management: Save Scene
// ------------------------------------------------------------

void Editor::SaveScene() {
    // Get the current scene path or use default save dialog
    const std::string& currentPath = m_app.GetScene().GetPath();
    if (!currentPath.empty()) {
        m_app.GetScene().Save(currentPath);
        m_unsavedChanges = false;
        AddLog("Scene saved: " + currentPath, LogEntry::Type::Success);
    } else {
        SaveSceneAs();
    }
}

// ------------------------------------------------------------
// Scene Management: Save Scene As
// ------------------------------------------------------------

void Editor::SaveSceneAs() {
    // Simple fixed path for now - in a real implementation would use a file dialog
    const std::string defaultPath = "untitled.gscene";
    m_app.GetScene().Save(defaultPath);
    m_unsavedChanges = false;
    AddLog("Scene saved as: " + defaultPath, LogEntry::Type::Success);
}

// ------------------------------------------------------------
// Undo/Redo Support
// ------------------------------------------------------------

void Editor::BeginUndo() {
    if (m_undoIndex < static_cast<int>(m_undoHistory.size())) {
        // Truncate history after current index (new actions after undo)
        m_undoHistory.resize(m_undoIndex);
    }
    m_undoHistory.push_back({});
    m_undoIndex++;
}

void Editor::EndUndo() {
    // Undo history entry is complete
}

void Editor::Undo() {
    if (m_undoIndex > 1 && !m_undoHistory.empty()) {
        m_undoIndex--;
        auto& action = m_undoHistory[m_undoIndex];
        // Apply inverse action
        if (action.type == "CreateObject") {
            m_app.GetScene().RemoveObject(action.objectId);
        } else if (action.type == "RemoveObject") {
            // Would need to restore the object
        } else if (action.type == "TransformChange") {
            // Restore previous transform
            // m_app.GetScene().GetObject(action.objectId).transform = action.prevTransform;
        }
        AddLog("Undo action", LogEntry::Type::Log);
    }
}

void Editor::Redo() {
    if (m_undoIndex < static_cast<int>(m_undoHistory.size())) {
        auto& action = m_undoHistory[m_undoIndex];
        // Apply action
        if (action.type == "CreateObject") {
            // m_app.GetScene().CreateObject(action.objectType, action.name);
        } else if (action.type == "RemoveObject") {
            // Would restore the object
        } else if (action.type == "TransformChange") {
            // Apply new transform
            // m_app.GetScene().GetObject(action.objectId).transform = action.newTransform;
        }
        m_undoIndex++;
        AddLog("Redo action", LogEntry::Type::Log);
    }
}

// ------------------------------------------------------------
// Selection Management
// ------------------------------------------------------------

void Editor::SetSelectedObjectId(int id) {
    m_selectedObjectId = id;
    if (id >= 0) {
        auto& objects = m_app.GetScene().GetObjects();
        if (static_cast<size_t>(id) < objects.size()) {
            m_selectionState.object = objects[id];
        }
    } else {
        m_selectionState = SelectionState{};
    }
}

// ------------------------------------------------------------
// Viewport: Handle Input
// ------------------------------------------------------------

void Editor::HandleViewportInput(float deltaTime) {
    // Camera control logic
    if (m_isPlaying) return;

    // Get camera
    Camera3D& camera = m_viewportCamera;

    // Mouse input for orbit/pan/zoom
    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
        float speed = 0.5f;
        Vector2 delta = {static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY())};
        camera.target.x -= delta.x * speed * deltaTime;
        camera.target.y -= delta.y * speed * deltaTime;
    }

    // Zoom with scroll
    camera.distance -= GetMouseWheelMoveV().y * 0.5f;
    if (camera.distance < 1.0f) camera.distance = 1.0f;
    if (camera.distance > 20.0f) camera.distance = 20.0f;

    // Update camera matrices using raymath
    // Set up the camera projection based on viewport size
    // In a full implementation, we'd need the viewport dimensions
    // For now, just update the camera
    UpdateCamera(&camera, deltaTime);
}

// ------------------------------------------------------------
// Draw Transform Gizmo
// ------------------------------------------------------------

void Editor::DrawTransformGizmo(Object* selectedObj) {
    if (!selectedObj || m_selectionState.activeGizmo == GizmoHandleType::None) return;

    // Determine if we're in local or world space based on modifier held
    bool localSpace = IsKeyDown("LeftShift");  // Shift = local space

    // Draw translation/rotation/scale gizmo based on active state
    if (m_selectionState.activeGizmo == GizmoHandleType::Translate) {
        // Translation gizmo - draw 3 arrows for X, Y, Z
        Vector3 pos = selectedObj->transform.position;
        float handleSize = 0.5f;

        // X axis - red line
        Color axisColor = localSpace ? DARK_RED : RED;
        DrawLine3D({pos.x, pos.y, pos.z}, {pos.x + handleSize, pos.y, pos.z}, axisColor);
        // Y axis - green line
        axisColor = localSpace ? DARK_GREEN : GREEN;
        DrawLine3D({pos.x, pos.y, pos.z}, {pos.x, pos.y + handleSize, pos.z}, axisColor);
        // Z axis - blue line
        axisColor = localSpace ? DARK_BLUE : BLUE;
        DrawLine3D({pos.x, pos.y, pos.z}, {pos.x, pos.y, pos.z + handleSize}, axisColor);
    } else if (m_selectionState.activeGizmo == GizmoHandleType::Rotate) {
        // Rotation gizmo - draw circular arcs using lines
        Vector3 pos = selectedObj->transform.position;
        float radius = 1.0f;
        int segments = 16;

        // X rotation arc (in YZ plane) - draw lines to show the arc
        for (int i = 0; i <= segments; ++i) {
            float angle1 = (float)i / segments * 90.0f * DEG2RAD;
            float angle2 = (float)(i + 1) / segments * 90.0f * DEG2RAD;
            Vector3 p1 = {pos.x, pos.y + radius * std::sin(angle1), pos.z + radius * std::cos(angle1)};
            Vector3 p2 = {pos.x, pos.y + radius * std::sin(angle2), pos.z + radius * std::cos(angle2)};
            DrawLine3D(p1, p2, kElectricBlue);
        }
        // Y rotation arc (in XZ plane)
        for (int i = 0; i <= segments; ++i) {
            float angle1 = (float)i / segments * 90.0f * DEG2RAD;
            float angle2 = (float)(i + 1) / segments * 90.0f * DEG2RAD;
            Vector3 p1 = {pos.x + radius * std::cos(angle1), pos.y, pos.z + radius * std::sin(angle1)};
            Vector3 p2 = {pos.x + radius * std::cos(angle2), pos.y, pos.z + radius * std::sin(angle2)};
            DrawLine3D(p1, p2, kEmeraldGreen);
        }
        // Z rotation arc (in XY plane)
        for (int i = 0; i <= segments; ++i) {
            float angle1 = (float)i / segments * 90.0f * DEG2RAD;
            float angle2 = (float)(i + 1) / segments * 90.0f * DEG2RAD;
            Vector3 p1 = {pos.x + radius * std::cos(angle1), pos.y + radius * std::sin(angle1), pos.z};
            Vector3 p2 = {pos.x + radius * std::cos(angle2), pos.y + radius * std::sin(angle2), pos.z};
            DrawLine3D(p1, p2, kSapphireBlue);
        }
    } else if (m_selectionState.activeGizmo == GizmoHandleType::Scale) {
        // Scale gizmo - draw uniform scale handles
        Vector3 pos = selectedObj->transform.position;
        float handleSize = 0.5f;
        DrawSphere({pos.x, pos.y, pos.z}, handleSize, kEmeraldGreen);
    }
}

// ------------------------------------------------------------
// Draw Menu Bar
// ------------------------------------------------------------

void Editor::DrawMenuBar() {
    if (!ImGuiBeginMainMenuBar()) return;

    // File menu
    if (ImGuiBeginMenu("File")) {
        if (ImGuiMenuItem("New Scene")) { NewScene(); }
        if (ImGuiMenuItem("Open Scene")) { OpenScene(""); }
        if (ImGuiMenuItem("Save Scene")) { SaveScene(); }
        if (ImGuiMenuItem("Save Scene As")) { SaveSceneAs(); }
        if (ImGuiMenuItem("Exit")) { m_app.RequestClose(); }
        ImGuiEndMenu();
    }

    // Edit menu
    if (ImGuiBeginMenu("Edit")) {
        if (ImGuiBeginMenu("Undo")) {
            if (ImGuiMenuItem("Undo")) { Undo(); }
            ImGuiEndMenu();
        }
        if (ImGuiBeginMenu("Redo")) {
            if (ImGuiMenuItem("Redo")) { Redo(); }
            ImGuiEndMenu();
        }
        ImGuiEndMenu();
    }

    // Tools menu
    if (ImGuiBeginMenu("Tools")) {
        if (ImGuiMenuItem("Place Actors")) { m_placeActorMode = !m_placeActorMode; }
        if (ImGuiMenuItem("Outliner")) { m_showOutliner = !m_showOutliner; }
        if (ImGuiMenuItem("Inspector")) { m_showDetails = !m_showDetails; }
        if (ImGuiMenuItem("Content Browser")) { m_showContentBrowser = !m_showContentBrowser; }
        if (ImGuiMenuItem("Console")) { m_showConsole = !m_showConsole; }
        if (ImGuiMenuItem("Output Log")) { m_showOutputLog = !m_showOutputLog; }
        ImGuiEndMenu();
    }

    // Viewport menu
    if (ImGuiBeginMenu("Viewport")) {
        if (ImGuiMenuItem("Grid")) { m_showGrid = !m_showGrid; }
        if (ImGuiMenuItem("Axes")) { m_showAxes = !m_showAxes; }
        if (ImGuiMenuItem("Gizmo")) { m_showGizmo = !m_showGizmo; }
        if (ImGuiMenuItem("Coordinates")) { m_showCoordinates = !m_showCoordinates; }
        ImGuiEndMenu();
    }

    // Help menu
    if (ImGuiBeginMenu("Help")) {
        if (ImGuiMenuItem("Contents")) { /* Open docs */ }
        if (ImGuiMenuItem("About")) { /* Show about */ }
        ImGuiEndMenu();
    }

    ImGuiEndMainMenuBar();
}

// ------------------------------------------------------------
// Draw Toolbar
// ------------------------------------------------------------

void Editor::DrawToolbar() {
    ImGuiSetNextWindowSize(ImVec2(0, kButtonHeight + kStandardPadding * 2), ImGuiCond_FirstUseEver);
    if (!ImGuiBeginToolBar("##Toolbar")) return;

    // File actions
    if (ImGuiToolButton("##New", "New Scene", "##NewIcon")) { NewScene(); }
    if (ImGuiToolButton("##Open", "Open Scene", "##OpenIcon")) { OpenScene(""); }
    if (ImGuiToolButton("##Save", "Save Scene", "##SaveIcon")) { SaveScene(); }
    ImGuiSeparator();

    // Object creation tools (moved to be near gizmo mode controls)
    if (ImGuiToolButton("##Cube", "Cube", "##CubeIcon")) { CreateObject(ObjectType::Cube); }
    if (ImGuiToolButton("##Sphere", "Sphere", "##SphereIcon")) { CreateObject(ObjectType::Sphere); }
    if (ImGuiToolButton("##Plane", "Plane", "##PlaneIcon")) { CreateObject(ObjectType::Plane); }
    ImGuiSeparator();

    // Mode buttons
    if (ImGuiToolButton("##Select", "Select", m_selectionMode == SelectionMode::Object ? ImGuiButtonFlags_Pressed : 0)) {
        m_selectionMode = SelectionMode::Object;
    }
    if (ImGuiToolButton("##Move", "Move", m_selectionMode == SelectionMode::Move ? ImGuiButtonFlags_Pressed : 0)) {
        m_selectionMode = SelectionMode::Move;
    }
    if (ImGuiToolButton("##Rotate", "Rotate", m_selectionMode == SelectionMode::Rotate ? ImGuiButtonFlags_Pressed : 0)) {
        m_selectionMode = SelectionMode::Rotate;
    }
    if (ImGuiToolButton("##Scale", "Scale", m_selectionMode == SelectionMode::Scale ? ImGuiButtonFlags_Pressed : 0)) {
        m_selectionMode = SelectionMode::Scale;
    }
    ImGuiSeparator();

    // Play mode buttons
    if (ImGuiToolButton("##Play", "Play", m_isPlaying ? ImGuiButtonFlags_Pressed : 0)) {
        StartPlayMode();
    }
    if (ImGuiToolButton("##Pause", "Pause", m_isPaused ? ImGuiButtonFlags_Pressed : 0)) {
        TogglePlayPause();
    }
    if (ImGuiToolButton("##Stop", "Stop", !m_isPlaying && !m_isPaused ? ImGuiButtonFlags_Pressed : 0)) {
        StopPlayMode();
    }

    ImGuiEndToolBar();
}

// Helper: Draw toolbar button
bool Editor::ImGuiToolButton(const char* id, const char* label, ImGuiButtonFlags flags) {
    // Use ImGuiButton with specific size
    return ImGuiButton(id, ImVec2(kButtonHeight, kButtonHeight), label, flags);
}

// ------------------------------------------------------------
// Draw Outliner Panel
// ------------------------------------------------------------

void Editor::DrawOutliner() {
    ImGuiSetNextWindowSize(ImVec2(200, 0), ImGuiCond_FirstUseEver);
    if (!ImGuiBegin("Outliner", &m_showOutliner)) {
        ImGuiEnd();
        return;
    }

    // Search filter
    if (ImGuiInputText("##OutlinerSearch", &m_outlinerSearchString, ImGuiInputFlags_EnterReturnsFocus)) {
        // Filter applied
    }

    // Actor library section - using the actor library from the header
    static bool actorLibraryInitialized = false;
    if (!actorLibraryInitialized) {
        InitializeActorLibrary();
        actorLibraryInitialized = true;
    }

    // Outliner list of scene objects
    ImGuiBeginChild("##OutlinerList", ImVec2(0, 0), true);

    auto& scene = m_app.GetScene();
    auto& objects = scene.GetObjects();

    // Search filter
    std::string filteredSearch = m_outlinerSearchString;
    std::transform(filteredSearch.begin(), filteredSearch.end(), filteredSearch.begin(), ::tolower);

    for (size_t i = 0; i < objects.size(); ++i) {
        auto& obj = objects[i];
        std::string objName = obj.name;
        std::string lowerName = objName;
        std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);

        // Apply search filter
        if (!filteredSearch.empty() && lowerName.find(filteredSearch) == std::string::npos) {
            continue;
        }

        // Build display name with type indicator
        std::string displayName = objName;
        if (obj.type == ObjectType::Cube) displayName += " (Cube)";
        else if (obj.type == ObjectType::Sphere) displayName += " (Sphere)";
        else if (obj.type == ObjectType::Plane) displayName += " (Plane)";
        else if (obj.type == ObjectType::Empty) displayName += " (Empty)";

        // Selection state
        bool isSelected = (m_selectedObjectId == static_cast<int>(i));

        // Drag source setup
        ImGuiPushID(static_cast<int>(i));
        if (ImGuiSelectable(displayName.c_str(), isSelected)) {
            SetSelectedObjectId(static_cast<int>(i));
        }

        // Context menu on right-click
        if (ImGuiBeginPopupContextItem()) {
            if (ImGuiMenuItem("Select")) {
                SetSelectedObjectId(static_cast<int>(i));
            }
            if (ImGuiMenuItem("Delete")) {
                m_app.GetScene().RemoveObject(obj.id);
                m_unsavedChanges = true;
                AddLog("Deleted object: " + obj.name, LogEntry::Type::Success);
            }
            if (ImGuiMenuItem("Duplicate")) {
                // Would duplicate the object
                m_unsavedChanges = true;
                AddLog("Duplicated object: " + obj.name, LogEntry::Type::Log);
            }
            ImGuiEndPopup();
        }

        ImGuiPopID();
    }

    ImGuiEndChild();
    ImGuiEnd();
}

// ------------------------------------------------------------
// Draw Details Inspector Panel
// ------------------------------------------------------------

void Editor::DrawDetails() {
    ImGuiSetNextWindowSize(ImVec2(250, 0), ImGuiCond_FirstUseEver);
    if (!ImGuiBegin("Inspector", &m_showDetails)) {
        ImGuiEnd();
        return;
    }

    // Search filter
    if (ImGuiInputText("##DetailsSearch", &m_detailsSearchString, ImGuiInputFlags_EnterReturnsFocus)) {
        // Filter applied
    }

    // If no object selected, show placeholder
    if (m_selectedObjectId < 0) {
        ImGuiTextUnformatted("Select an object to inspect its properties");
        ImGuiSeparator();

        if (ImGuiButton("Add Empty Object")) {
            m_app.GetScene().CreateObject(ObjectType::Empty, "Selected Object");
            SetSelectedObjectId(0);
        }
        ImGuiEnd();
        return;
    }

    // Get selected object
    auto& scene = m_app.GetScene();
    auto& objects = scene.GetObjects();

    if (static_cast<size_t>(m_selectedObjectId) >= objects.size()) {
        ImGuiTextUnformatted("Invalid selection");
        ImGuiEnd();
        return;
    }

    auto& obj = objects[m_selectedObjectId];

    // Object name input
    if (ImGuiInputText("##ObjectName", &obj.name, ImGuiInputFlags_AutoSelectAll)) {
        AddLog("Renamed object to: " + obj.name, LogEntry::Type::Success);
    }
    if (ImGuiButton("Rename")) {
        AddLog("Renamed object to: " + obj.name, LogEntry::Type::Success);
    }
    ImGuiSeparator();

    // Position
    ImGuiTextUnformatted("Position");
    float pos[3] = {obj.transform.position.x, obj.transform.position.y, obj.transform.position.z};
    if (ImGuiDragFloat3("##Position", pos, 0.1f)) {
        obj.transform.position = {pos[0], pos[1], pos[2]};
        AddLog("Moved object to: " + std::to_string(obj.transform.position.x) + ", " + std::to_string(obj.transform.position.y) + ", " + std::to_string(obj.transform.position.z), LogEntry::Type::Log);
    }
    ImGuiSeparator();

    // Rotation
    ImGuiTextUnformatted("Rotation");
    float rot[3] = {obj.transform.rotation.x, obj.transform.rotation.y, obj.transform.rotation.z};
    if (ImGuiDragFloat3("##Rotation", rot, 0.1f)) {
        obj.transform.rotation = {rot[0], rot[1], rot[2]};
        AddLog("Rotated object", LogEntry::Type::Log);
    }
    ImGuiSeparator();

    // Scale
    ImGuiTextUnformatted("Scale");
    float scale[3] = {obj.transform.scale.x, obj.transform.scale.y, obj.transform.scale.z};
    if (ImGuiDragFloat3("##Scale", scale, 0.1f)) {
        obj.transform.scale = {scale[0], scale[1], scale[2]};
        AddLog("Scaled object", LogEntry::Type::Log);
    }
    ImGuiSeparator();

    // Component toggles
    ImGuiCheckbox("##HasCollider", &obj.hasCollider);
    ImGuiSameLine();
    ImGuiCheckbox("##HasMeshRenderer", &obj.hasMeshRenderer);
    ImGuiSameLine();
    ImGuiCheckbox("##HasScript", &obj.hasScript);

    ImGuiSeparator();

    // Light properties (if has light)
    if (obj.hasLight) {
        ImGuiTextUnformatted("Light Properties");
        float lightColor[4] = {obj.light.color.r / 255.0f, obj.light.color.g / 255.0f, obj.light.color.b / 255.0f, obj.light.color.a / 255.0f};
        if (ImGuiColorEdit4("##LightColor", lightColor)) {
            obj.light.color = { (unsigned char)(lightColor[0] * 255), (unsigned char)(lightColor[1] * 255), (unsigned char)(lightColor[2] * 255), (unsigned char)(lightColor[3] * 255) };
        }
        ImGuiDragFloat("##LightIntensity", &obj.light.intensity, 0.1f);
        ImGuiDragFloat("##LightRange", &obj.light.range, 0.1f);
    }

    ImGuiSeparator();

    // Collider properties (if has collider)
    if (obj.hasCollider) {
        ImGuiTextUnformatted("Collider Properties");
        float colliderCenter[3] = {obj.collider.center.x, obj.collider.center.y, obj.collider.center.z};
        if (ImGuiDragFloat3("##ColliderCenter", colliderCenter, 0.1f)) {
            obj.collider.center = {colliderCenter[0], colliderCenter[1], colliderCenter[2]};
        }
        float colliderSize[3] = {obj.collider.size.x, obj.collider.size.y, obj.collider.size.z};
        if (ImGuiDragFloat3("##ColliderSize", colliderSize, 0.1f)) {
            obj.collider.size = {colliderSize[0], colliderSize[1], colliderSize[2]};
        }
        ImGuiCheckbox("##ColliderIsTrigger", &obj.collider.isTrigger);
    }

    ImGuiSeparator();

    // Camera properties (if has camera)
    if (obj.hasCamera) {
        ImGuiTextUnformatted("Camera Properties");
        ImGuiCheckbox("##CameraEnabled", &obj.camera.enabled);
        ImGuiSameLine();
        ImGuiCheckbox("##CameraPrimary", &obj.camera.primary);
        ImGuiDragFloat("##CameraFOV", &obj.camera.fieldOfView, 1.0f, 0.1f, 179.9f);
        ImGuiDragFloat("##CameraNearClip", &obj.camera.nearClip, 0.1f, 0.001f, 100.0f);
        ImGuiDragFloat("##CameraFarClip", &obj.camera.farClip, 1.0f, 1.0f, 100000.0f);
    }

    // Script properties (if has script)
    if (obj.hasScript) {
        ImGuiTextUnformatted("Script Properties");
        // Simple read-only display of script source
        ImGuiInputTextMultiline("##ScriptSource", &obj.script.source[0], obj.script.source.size() + 1, ImGuiInputTextFlags_ReadOnly);
    }

    ImGuiEnd();
}

// ------------------------------------------------------------
// Draw Content Browser Panel
// ------------------------------------------------------------

void Editor::DrawContentBrowser() {
    ImGuiSetNextWindowSize(ImVec2(250, 0), ImGuiCond_FirstUseEver);
    if (!ImGuiBegin("Content Browser", &m_showContentBrowser)) {
        ImGuiEnd();
        return;
    }

    // Search filter
    if (ImGuiInputText("##ContentSearch", &m_contentBrowserSearchString, ImGuiInputFlags_EnterReturnsFocus)) {
        // Filter applied
    }

    // Content library initialization
    static bool contentLibInitialized = false;
    if (!contentLibInitialized) {
        PopulateContentBrowser();
        contentLibInitialized = true;
    }

    // Asset library sections
    if (ImGuiBeginTabBar("##ContentLibraryTabBar")) {
        // Scenes
        if (ImGuiBeginTabItem("Scenes", nullptr, ImGuiTabItemFlags_None)) {
            ImGuiTextUnformatted("Scenes will appear here");
            ImGuiEndTabItem();
        }
        ImGuiSameLine();
        // Scripts
        if (ImGuiBeginTabItem("Scripts", nullptr, ImGuiTabItemFlags_None)) {
            ImGuiTextUnformatted("Scripts will appear here");
            ImGuiEndTabItem();
        }
        ImGuiSameLine();
        // Materials
        if (ImGuiBeginTabItem("Materials", nullptr, ImGuiTabItemFlags_None)) {
            ImGuiTextUnformatted("Materials will appear here");
            ImGuiEndTabItem();
        }
        ImGuiSameLine();
        // Meshes
        if (ImGuiBeginTabItem("Meshes", nullptr, ImGuiTabItemFlags_None)) {
            ImGuiTextUnformatted("Meshes will appear here");
            ImGuiEndTabItem();
        }
        ImGuiEndTabBar();
    }

    // Content list area
    ImGuiBeginChild("##ContentList", ImVec2(0, 0), true);

    // Display placeholder content
    ImGuiTextUnformatted("Assets will appear here");
    ImGuiSeparator();

    // Drag and drop area
    ImGuiTextUnformatted("Drag assets from here to the viewport to use them");
    ImGuiEndChild();
    ImGuiEnd();
}

// ------------------------------------------------------------
// Draw Console Panel
// ------------------------------------------------------------

void Editor::DrawConsole() {
    ImGuiSetNextWindowSize(ImVec2(500, 200), ImGuiCond_FirstUseEver);
    if (!ImGuiBegin("Console", &m_showConsole)) {
        ImGuiEnd();
        return;
    }

    // Console command input
    static char inputBuffer[256] = "";
    if (ImGuiInputText("##ConsoleInput", inputBuffer, IM_ARRAYSIZE(inputBuffer))) {
        // Handle input
    }

    if (ImGuiIsItemFocused() && ImGuiIsKeyPressed(ImGuiKey_Enter)) {
        // Execute command
        std::string cmd = inputBuffer;
        AddLog("> " + cmd, LogEntry::Type::Log);
        inputBuffer[0] = '\0';
    }

    ImGuiEnd();
}

// ------------------------------------------------------------
// Draw Output Log Panel
// ------------------------------------------------------------

void Editor::DrawOutputLog() {
    ImGuiSetNextWindowSize(ImVec2(300, 0), ImGuiCond_FirstUseEver);
    if (!ImGuiBegin("Output Log", &m_showOutputLog)) {
        ImGuiEnd();
        return;
    }

    // Log level filters
    if (ImGuiBeginTabBar("##LogLevelTabBar")) {
        // All levels
        if (ImGuiTabItemButton("##LogAll", ImGuiButtonFlags_Pressed)) { /* All levels */ }
        ImGuiSameLine();
        // Log level
        if (ImGuiTabItemButton("##LogLog", ImGuiButtonFlags_Pressed)) { /* Log level */ }
        ImGuiSameLine();
        // Warning level
        if (ImGuiTabItemButton("##LogWarning", ImGuiButtonFlags_Pressed)) { /* Warning level */ }
        ImGuiSameLine();
        // Error level
        if (ImGuiTabItemButton("##LogError", ImGuiButtonFlags_Pressed)) { /* Error level */ }
        ImGuiSameLine();
        // Success level
        if (ImGuiTabItemButton("##LogSuccess", ImGuiButtonFlags_Pressed)) { /* Success level */ }
        ImGuiEndTabBar();
    }

    // Log entries list
    ImGuiBeginChild("##LogList", ImVec2(0, 0), true);

    for (const auto& entry : m_logEntries) {
        ImGuiPushID(entry.message.c_str());

        // Color code based on type
        ImVec4 color = {kPrimaryText[0], kPrimaryText[1], kPrimaryText[2], kPrimaryText[3]};
        if (entry.type == LogEntry::Type::Warning) color = {1.0f, 0.85f, 0.2f, 1.0f};
        else if (entry.type == LogEntry::Type::Error) color = {1.0f, 0.3f, 0.3f, 1.0f};
        else if (entry.type == LogEntry::Type::Success) color = {0.27f, 0.78f, 0.55f, 1.0f};

        ImGuiTextColored(color, "%s [%s]", entry.time.c_str(), entry.message.c_str());
        ImGuiPopID();
    }

    // Auto-scroll to bottom
    if (ImGuiScrollY > 0.0f) {
        ImGuiSetScrollHereY(1.0f);
    }

    ImGuiEndChild();
    ImGuiEnd();
}

// ------------------------------------------------------------
// Draw Lua Script Editor Panel
// ------------------------------------------------------------

void Editor::DrawLuaScriptEditor() {
    ImGuiSetNextWindowSize(ImVec2(400, 0), ImGuiCond_FirstUseEver);
    if (!ImGuiBegin("Script Editor", &m_showLuaScriptEditor)) {
        ImGuiEnd();
        return;
    }

    // Header with controls
    if (ImGuiBeginTabBar("##ScriptTabBar")) {
        // Current script tab
        if (ImGuiBeginTabItem("Main Script", nullptr, ImGuiTabItemFlags_None)) {
            // Script controls
            if (ImGuiButton("Play##ScriptPlay")) {
                OnScriptPlay();
            }
            ImGuiSameLine();
            if (ImGuiButton("Pause##ScriptPause")) {
                OnScriptPause();
            }
            ImGuiSameLine();
            if (ImGuiButton("Stop##ScriptStop")) {
                OnScriptStop();
            }
            ImGuiSeparator();

            // Editor area - use TextEditor
            // Initialize from the current script if needed
            static char scriptBuffer[8192] = "";
            // Get current script content
            // ImGuiInputTextMultiline("##ScriptEditor", scriptBuffer, IM_ARRAYSIZE(scriptBuffer), ImGuiInputTextFlags_None);

            ImGuiEndTabItem();
        }
        ImGuiEndTabBar();
    }

    ImGuiEnd();
}

// ------------------------------------------------------------
// Initialize Lua Editor
// ------------------------------------------------------------

void Editor::InitializeLuaEditor() {
    // Initialize the Lua code editor component
    // The LuaCodeEditor class uses TextEditor from TextureEditor.h
    // Set up font and default settings
}

// ------------------------------------------------------------
// Draw Gizmo Handles
// ------------------------------------------------------------

void Editor::DrawGizmoHandles(Object* selectedObj) {
    if (!selectedObj) return;

    // Draw translation, rotation, and scale gizmo handles
    // based on m_selectionState.activeGizmo

    if (m_selectionState.activeGizmo == GizmoHandleType::Translate) {
        // Draw 3 colored arrows for XYZ translation
        Vector3 pos = selectedObj->transform.position;

        // X axis - red
        DrawLine3D({pos.x, pos.y, pos.z}, {pos.x + 1.0f, pos.y, pos.z}, RED);
        // Y axis - green
        DrawLine3D({pos.x, pos.y, pos.z}, {pos.x, pos.y + 1.0f, pos.z}, GREEN);
        // Z axis - blue
        DrawLine3D({pos.x, pos.y, pos.z}, {pos.x, pos.y, pos.z + 1.0f}, BLUE);
    }
    else if (m_selectionState.activeGizmo == GizmoHandleType::Rotate) {
        // Draw rotation arcs around each axis using line strips
        Vector3 pos = selectedObj->transform.position;
        float radius = 1.0f;
        int segments = 16;

        // X rotation arc (in YZ plane) - draw lines to show the arc
        for (int i = 0; i <= segments; ++i) {
            float angle1 = (float)i / segments * 90.0f * DEG2RAD;
            float angle2 = (float)(i + 1) / segments * 90.0f * DEG2RAD;
            Vector3 p1 = {pos.x, pos.y + radius * std::sin(angle1), pos.z + radius * std::cos(angle1)};
            Vector3 p2 = {pos.x, pos.y + radius * std::sin(angle2), pos.z + radius * std::cos(angle2)};
            DrawLine3D(p1, p2, kElectricBlue);
        }
        // Y rotation arc (in XZ plane)
        for (int i = 0; i <= segments; ++i) {
            float angle1 = (float)i / segments * 90.0f * DEG2RAD;
            float angle2 = (float)(i + 1) / segments * 90.0f * DEG2RAD;
            Vector3 p1 = {pos.x + radius * std::cos(angle1), pos.y, pos.z + radius * std::sin(angle1)};
            Vector3 p2 = {pos.x + radius * std::cos(angle2), pos.y, pos.z + radius * std::sin(angle2)};
            DrawLine3D(p1, p2, kEmeraldGreen);
        }
        // Z rotation arc (in XY plane)
        for (int i = 0; i <= segments; ++i) {
            float angle1 = (float)i / segments * 90.0f * DEG2RAD;
            float angle2 = (float)(i + 1) / segments * 90.0f * DEG2RAD;
            Vector3 p1 = {pos.x + radius * std::cos(angle1), pos.y + radius * std::sin(angle1), pos.z};
            Vector3 p2 = {pos.x + radius * std::cos(angle2), pos.y + radius * std::Sin(angle2), pos.z};
            DrawLine3D(p1, p2, kSapphireBlue);
        }
    }
    else if (m_selectionState.activeGizmo == GizmoHandleType::Scale) {
        // Draw scale handles at the corners
        Vector3 pos = selectedObj->transform.position;
        float handleSize = 0.5f;
        DrawSphere({pos.x + 1, pos.y, pos.z}, handleSize, kElectricBlue);
        DrawSphere({pos.x - 1, pos.y, pos.z}, handleSize, kElectricBlue);
        DrawSphere({pos.x, pos.y + 1, pos.z}, handleSize, kEmeraldGreen);
        DrawSphere({pos.x, pos.y - 1, pos.z}, handleSize, kEmeraldGreen);
        DrawSphere({pos.x, pos.y, pos.z + 1}, handleSize, kSapphireBlue);
        DrawSphere({pos.x, pos.y, pos.z - 1}, handleSize, kSapphireBlue);
    }
}

// ------------------------------------------------------------
// Draw Viewport 3D
// ------------------------------------------------------------

void Editor::DrawViewport() {
    // Calculate viewport dimensions
    ImGuiIO& io = ImGui::GetIO();
    ImGuiWindow* viewportWindow = ImGui::GetCurrentWindow();
    ImGuiID viewportId = ImGui::GetID("Viewport");

    // Begin scrolling group
    ImGuiSetNextItemWidth(-1);

    // Viewport 3D region
    ImGuiPushStyleColor(ImGuiCol_ChildBg, ImVec4(0.08f, 0.08f, 0.10f, 1.0f));
    ImGuiBeginChild("##ViewportChild", ImVec2(0, 0), true);

    // Get draw list and begin 3D
    ImDrawList* drawList = ImGui::GetWindowDrawList();

    // Handle input and camera
    HandleViewportInput(ImGui::GetIO().DeltaTime);

    // Begin 3D mode
    BeginMode3D(m_viewportCamera);

    // Clear background
    ClearBackground(kMatteBlack);

    // Draw grid floor
    DrawGridFloor();

    // Draw axes
    if (m_showAxes) {
        DrawAxes();
    }

    // Draw grid
    if (m_showGrid) {
        DrawGridFloor();
    }

    // Draw lighting
    DrawLighting();

    // Draw selected object gizmo
    if (m_selectedObjectId >= 0) {
        auto& scene = m_app.GetScene();
        auto& objects = scene.GetObjects();
        if (static_cast<size_t>(m_selectedObjectId) < objects.size()) {
            Object* selectedObj = &objects[m_selectedObjectId];
            if (selectedObj) {
                DrawTransformGizmo(selectedObj);
                DrawGizmoHandles(selectedObj);
            }
        }
    }

    // Draw all scene objects
    DrawSceneObjects();

    // End 3D mode
    EndMode3D();

    // Draw overlay UI on top
    // Draw viewport overlays (grid, coordinates, etc.)
    if (m_showGrid) {
        DrawViewportGrid();
    }
    if (m_showCoordinates) {
        DrawViewportCoordinates();
    }
    if (m_showCameraInfo) {
        DrawCameraInfo();
    }

    ImGuiEndChild();
    ImGuiPopStyleColor();
}

// ------------------------------------------------------------
// Draw Grid Floor
// ------------------------------------------------------------

void Editor::DrawGridFloor() {
    // Draw a grid floor plane in the viewport
    const int gridSize = 20;  // 20x20 grid
    const float gridStep = 1.0f;  // 1 unit per square

    for (int i = -gridSize; i <= gridSize; ++i) {
        // X lines
        DrawLine3D({static_cast<float>(i), 0.0f, -static_cast<float>(gridSize)},
                   {static_cast<float}(i), 0.0f, static_cast<float>(gridSize)},
                   kBorder);
        // Z lines
        DrawLine3D({-static_cast<float>(gridSize), 0.0f, static_cast<float>(i)},
                   {static_cast<float>(gridSize), 0.0f, static_cast<float>(i)},
                   kBorder);
    }
}

// ------------------------------------------------------------
// Draw Axes
// ------------------------------------------------------------

void Editor::DrawAxes() {
    float axisLength = 3.0f;

    // X axis - red line with cone arrowhead
    DrawLine3D({0, 0, 0}, {axisLength, 0, 0}, RED);
    // Draw cone at end of X axis
    DrawTriangle3D({axisLength, 0, 0}, {axisLength - 0.5f, 0.3f, 0}, {axisLength - 0.5f, -0.3f, 0}, RED);

    // Y axis - green line with cone arrowhead
    DrawLine3D({0, 0, 0}, {0, axisLength, 0}, GREEN);
    // Draw cone at end of Y axis
    DrawTriangle3D({0, axisLength, 0}, {-0.3f, axisLength - 0.5f, 0}, {0.3f, axisLength - 0.5f, 0}, GREEN);

    // Z axis - blue line with cone arrowhead
    DrawLine3D({0, 0, 0}, {0, 0, axisLength}, BLUE);
    // Draw cone at end of Z axis
    DrawTriangle3D({0, 0, axisLength}, {-0.3f, 0, axisLength - 0.5f}, {0.3f, 0, axisLength - 0.5f}, BLUE);
}

// ------------------------------------------------------------
// Draw Lighting
// ------------------------------------------------------------

void Editor::DrawLighting() {
    // Set up basic lighting for the viewport
    EnableLight0();

    // Set light position
    Vector3 lightPos = {5.0f, 5.0f, 5.0f};
    SetLightPosition(0, lightPos.x, lightPos.y, lightPos.z);

    // Set light color
    Color lightColor = { (unsigned char)(0.8f * 255), (unsigned char)(0.8f * 255), (unsigned char)(0.9f * 255), 255 };
    SetLightColor(0, lightColor.r, lightColor.g, lightColor.b);

    // Enable light 1 (ambient)
    EnableLight1();

    // Set ambient light
    Color ambientColor = { (unsigned char)(0.3f * 255), (unsigned char)(0.3f * 255), (unsigned char)(0.35f * 255), 255 };
    SetAmbientLight(ambientColor.r, ambientColor.g, ambientColor.b);
}

// ------------------------------------------------------------
// Draw Place Actors Buttons
// ------------------------------------------------------------

void Editor::DrawPlaceActorButtons() {
    // Place Actors panel area
    ImGuiSetNextWindowSize(ImVec2(200, 0), ImGuiCond_FirstUseEver);
    ImGuiBeginWindow("Place Actors", &m_placeActorMode);

    // Actor type buttons - using ActorType from header
    if (ImGuiButton("Cube", ImVec2(80, 28))) {
        m_app.GetScene().CreateObject(ObjectType::Cube, "New Cube");
        m_unsavedChanges = true;
        AddLog("Added Cube to scene", LogEntry::Type::Success);
    }
    ImGuiSameLine();
    if (ImGuiButton("Sphere", ImVec2(80, 28))) {
        m_app.GetScene().CreateObject(ObjectType::Sphere, "New Sphere");
        m_unsavedChanges = true;
        AddLog("Added Sphere to scene", LogEntry::Type::Success);
    }
    ImGuiSameLine();
    if (ImGuiButton("Empty", ImVec2(80, 28))) {
        m_app.GetScene().CreateObject(ObjectType::Empty, "New Empty");
        m_unsavedChanges = true;
        AddLog("Added Empty to scene", LogEntry::Type::Success);
    }
    ImGuiSeparator();

    // Light types
    ImGuiTextUnformatted("Lights");
    if (ImGuiButton("Dir Light", ImVec2(80, 28))) {
        m_app.GetScene().CreateObject(ObjectType::DirectionalLight, "Directional Light");
        // Note: DirectionalLight isn't in ObjectType, would need to add
        AddLog("Added Directional Light", LogEntry::Type::Success);
    }
    ImGuiSameLine();
    if (ImGuiButton("Point Light", ImVec2(80, 28))) {
        m_app.GetScene().CreateObject(ObjectType::PointLight, "Point Light");
        AddLog("Added Point Light", LogEntry::Type::Success);
    }
    ImGuiSameLine();
    if (ImGuiButton("Spot Light", ImVec2(80, 28))) {
        m_app.GetScene().CreateObject(ObjectType::SpotLight, "Spot Light");
        AddLog("Added Spot Light", LogEntry::Type::Success);
    }
    ImGuiSeparator();

    // Camera
    if (ImGuiButton("Camera", ImVec2(80, 28))) {
        m_app.GetScene().CreateObject(ObjectType::Camera, "Camera");
        AddLog("Added Camera", LogEntry::Type::Success);
    }

    ImGuiEndWindow();
}

// ------------------------------------------------------------
// Draw Transform Controls
// ------------------------------------------------------------

void Editor::DrawTransformControls() {
    // Translation, rotation, scale controls
    // Based on m_selectionMode and m_selectionState

    if (m_selectionMode == SelectionMode::Move && m_selectedObjectId >= 0) {
        // Show translation gizmo handles
        auto& scene = m_app.GetScene();
        auto& objects = scene.GetObjects();
        if (static_cast<size_t>(m_selectedObjectId) < objects.size()) {
            Object* obj = objects[m_selectedObjectId].get();
            if (obj) {
                DrawGizmoHandles(obj);
            }
        }
    }
    else if (m_selectionMode == SelectionMode::Rotate) {
        // Show rotation controls - could draw rotation gizmo
        if (m_selectedObjectId >= 0) {
            auto& scene = m_app.GetScene();
            auto& objects = scene.GetObjects();
            if (static_cast<size_t>(m_selectedObjectId) < objects.size()) {
                Object* obj = objects[m_selectedObjectId].get();
                if (obj) {
                    DrawGizmoHandles(obj);
                }
            }
        }
    }
    else if (m_selectionMode == SelectionMode::Scale) {
        // Show scale controls
        if (m_selectedObjectId >= 0) {
            auto& scene = m_app.GetScene();
            auto& objects = scene.GetObjects();
            if (static_cast<size_t>(m_selectedObjectId) < objects.size()) {
                Object* obj = objects[m_selectedObjectId].get();
                if (obj) {
                    // Draw scale handles
                    Vector3 pos = obj->transform.position;
                    float handleSize = 0.5f;
                    DrawSphere({pos.x, pos.y, pos.z}, handleSize, kEmeraldGreen);
                }
            }
        }
    }
}

// ------------------------------------------------------------
// Handle Window Events
// ------------------------------------------------------------

void Editor::OnWindowResize(int width, int height) {
    // Update viewport camera aspect ratio
    if (height > 0) {
        // Note: aspect ratio is handled by raylib when setting up the projection
    }
}

// ------------------------------------------------------------
// Play Mode: Start
// ------------------------------------------------------------

void Editor::StartPlayMode() {
    if (m_unsavedChanges) {
        AddLog("Cannot start play mode: unsaved changes detected. Save or discard changes first.", LogEntry::Type::Error);
        return;
    }
    m_isPlaying = true;
    m_isPaused = false;
    AddLog("Play mode started", LogEntry::Type::Success);

    // Freeze viewport interactions during play
    m_viewportCamera.frozen = true;

    // Notify scripts
    OnScriptPlay();
}

// ------------------------------------------------------------
// Play Mode: Pause/Resume
// ------------------------------------------------------------

void Editor::TogglePlayPause() {
    if (m_isPlaying) {
        m_isPaused = !m_isPaused;
        if (m_isPaused) {
            AddLog("Play mode paused", LogEntry::Type::Log);
            OnScriptPause();
        } else {
            AddLog("Play mode resumed", LogEntry::Type::Success);
            OnScriptPlay();
        }
    }
}

// ------------------------------------------------------------
// Play Mode: Stop
// ------------------------------------------------------------

void Editor::StopPlayMode() {
    m_isPlaying = false;
    m_isPaused = false;
    AddLog("Play mode stopped", LogEntry::Type::Success);

    // Unfreeze viewport
    m_viewportCamera.frozen = false;

    // Notify scripts
    OnScriptStop();
}

// ------------------------------------------------------------
// Script Events
// ------------------------------------------------------------

void Editor::OnScriptPlay() {
    AddLog("Script execution started", LogEntry::Type::Log);
    // Trigger script play events
}

void Editor::OnScriptPause() {
    AddLog("Script execution paused", LogEntry::Type::Log);
    // Trigger script pause events
}

void Editor::OnScriptStop() {
    AddLog("Script execution stopped", LogEntry::Type::Log);
    // Trigger script stop events
}

// ------------------------------------------------------------
// Draw Splitter (from EditorTheme.h)
// ------------------------------------------------------------

void Editor::DrawSplitter(const char* id, bool vertical, ImVec2 size, float minimum, float maximum, float thickness) {
    // Draw a resizable splitter bar between panels
    ImGuiIO& io = ImGui::GetIO();

    // Calculate hover detection
    // Get the current cursor position
    ImVec2 p0 = ImGui::GetCursorScreenPos();

    // Determine the second point based on orientation
    ImVec2 p1;
    if (vertical) {
        p1 = ImVec2(p0.x + thickness, p0.y + size.y);
    } else {
        p1 = ImVec2(p0.x + size.x, p0.y + thickness);
    }

    // Get style colors
    ImU32 col = ImGui::GetColorU32(ImGuiCol_Splitter);
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    drawList->AddRectFilled(p0, p1, col);

    // Test for interaction
    if (ImGuiIsMouseDragging(ImGuiMouseButton_Left, 0)) {
        // Drag interaction - would update panel sizes
        // Would need to track the drag start and current position
    }
}

// ------------------------------------------------------------
// Draw Scene Objects
// ------------------------------------------------------------

void Editor::DrawSceneObjects() {
    // Draw all objects in the scene
    auto& scene = m_app.GetScene();
    auto& objects = scene.GetObjects();

    for (auto& obj : objects) {
        // Draw each object as a simple sphere at its position
        // Color based on object type
        Color objColor = WHITE;
        if (obj.type == ObjectType::Cube) objColor = RED;
        else if (obj.type == ObjectType::Sphere) objColor = GREEN;
        else if (obj.type == ObjectType::Plane) objColor = BLUE;
        else if (obj.type == ObjectType::Empty) objColor = YELLOW;

        DrawSphere(obj.transform.position, 0.5f, objColor);
    }
}

// ------------------------------------------------------------
// Draw Viewport Grid (overlay)
// ------------------------------------------------------------

void Editor::DrawViewportGrid() {
    // Draw a grid overlay on the viewport
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImVec2 pos = ImGui::GetCursorScreenPos();
    ImVec2 size = ImGui::GetWindowSize();

    // Draw simple grid lines
    for (int i = 0; i < 10; ++i) {
        float x = pos.x + (size.x / 10.0f) * i;
        drawList->AddLine(ImVec2(x, pos.y), ImVec2(x, pos.y + size.y), IM_COL32(50, 50, 50, 255));
        float y = pos.y + (size.y / 10.0f) * i;
        drawList->AddLine(ImVec2(pos.x, y), ImVec2(pos.x + size.x, y), IM_COL32(50, 50, 50, 255));
    }
}

// ------------------------------------------------------------
// Draw Viewport Coordinates (overlay)
// ------------------------------------------------------------

void Editor::DrawViewportCoordinates() {
    // Draw coordinate axes overlay in the viewport
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImVec2 pos = ImGui::GetCursorScreenPos();
    ImVec2 size = ImGui::GetWindowSize();

    // Draw X, Y, Z labels at corners
    drawList->AddText(ImVec2(pos.x + 5, pos.y + 5), IM_COL32(255, 255, 255, 255), "X");
    drawList->AddText(ImVec2(pos.x + size.x - 20, pos.y + 5), IM_COL32(255, 255, 255, 255), "Y");
    drawList->AddText(ImVec2(pos.x + 5, pos.y + size.y - 20), IM_COL32(255, 255, 255, 255), "Z");
}

// ------------------------------------------------------------
// Draw Camera Info (overlay)
// ------------------------------------------------------------

void Editor::DrawCameraInfo() {
    // Draw camera information overlay
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImVec2 pos = ImGui::GetCursorScreenPos();

    // Simple camera info text
    DrawText("Camera: Perspective", (int)pos.x, (int)pos.y, 14, WHITE);
}

// ------------------------------------------------------------
// End namespace
// ------------------------------------------------------------

} // namespace EditorUI
} // namespace Engine