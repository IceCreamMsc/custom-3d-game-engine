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

// ------------------------------------------------------------
// Constructor / Destructor
// ------------------------------------------------------------

Engine::EditorUI::Editor::Editor(Application& app)
    : m_app(app)
{
    // Initialize viewport camera
    m_viewportCamera.position = { 8.0f, 6.0f, 8.0f };
    m_viewportCamera.target = { 0.0f, 0.0f, 0.0f };
    m_viewportCamera.up = { 0.0f, 1.0f, 0.0f };
    m_viewportCamera.fovy = 45.0f;
    m_viewportCamera.projection = CAMERA_PERSPECTIVE;

    // Initialize actor library
    InitializeActorLibrary();

    // Initialize content browser
    PopulateContentBrowser();

    // Initialize output log
    AddLog("Editor session started.");
    AddLog("Initializing editor systems...");
    AddLog("Editor ready.", LogEntry::Type::Success);
}

Engine::EditorUI::Editor::~Editor() {
    // Cleanup
}

// ------------------------------------------------------------
// Main draw function
// ------------------------------------------------------------

void Engine::EditorUI::Editor::Draw()
{
    // Start ImGui frame
    rlImGuiBeginDraw();

    // --- Main UI Layout ---

    // 1. Main menu bar
    DrawMenuBar();

    // 2. Top toolbar
    DrawToolbar();

    // 3. Main area: left panel + center viewport + right panels
    //    Using ImGui's explicit layout

    ImGuiIO& io = ImGui::GetIO();

    // Calculate layout: left width, right width, viewport takes rest
    float totalWidth = io.DisplaySize.x;
    float leftPanelWidth = 220.0f;
    float rightPanelWidth = 260.0f;
    float viewportWidth = totalWidth - leftPanelWidth - rightPanelWidth - 16.0f;  // padding

    // Clamp viewport width
    if (viewportWidth < 400.0f) viewportWidth = 400.0f;
    if (viewportWidth > totalWidth * 0.6f) viewportWidth = totalWidth * 0.6f;

    // ---- Left panel: Place Actors ----
    ImGui::SetNextWindowPos({ 0, io.DisplaySize.y * 0.06f });
    ImGui::SetNextWindowSize({ leftPanelWidth, io.DisplaySize.y * 0.88f });
    ImGui::Begin("##PlaceActors", nullptr,
        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_HorizontalScrollbar);

    // Search bar at top
    ImGui::SetCursorPosY(8.0f);
    ImGui::PushItemWidth(-16.0f);
    if (ImGui::InputText("##PlaceActorSearch", &m_placeActorSearchString, ImGuiInputTextFlags_AutoSelectAll | ImGuiInputFlags_EnterReturnsFocus)) {
        // Search handled on draw
    }
    ImGui::SameLine();
    if (ImGui::Button("Clear", ImVec2(50, 0))) {
        m_placeActorSearchString.clear();
    }

    ImGui::Spacing();

    // Actor list - scrollable
    ImGui::BeginChild("##ActorList", ImVec2(0, -ImGui::GetFontSize() * 14), true, ImGuiWindowFlags_HorizontalScrollbar);

    auto& actorLibrary = GetActorLibrary();
    for (int i = 0; i < (int)actorLibrary.size(); ++i) {
        const auto& entry = actorLibrary[i];

        // Filter by search
        if (!m_placeActorSearchString.empty()) {
            std::string lowerSearch = m_placeActorSearchString;
            std::transform(lowerSearch.begin(), lowerSearch.end(), lowerSearch.begin(), ::tolower);
            std::string lowerName = entry.name;
            std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);
            std::string lowerIcon = entry.icon;
            std::transform(lowerIcon.begin(), lowerIcon.end(), lowerIcon.begin(), ::tolower);
            if (lowerName.find(lowerSearch) == std::string::npos &&
                lowerIcon.find(lowerSearch) == std::string::npos) {
                continue;
            }
        }

        // Button for each actor
        ImGui::PushID(i);
        bool clicked = ImGui::Button(entry.name.c_str(), ImVec2(-1, ImGui::GetFontSize() + 4.0f));

        // Drag source setup
        if (ImGui::BeginDragDropSource(ImGuiDragDropSourceFlags_None)) {
            PlaceActorPayload payload;
            payload.type = entry.type;
            payload.name = entry.name;
            payload.spawnPosition = { 0.0f, 0.5f, 0.0f };  // default Y-up
            payload.name.c_str();  // dummy to avoid unused
            ImGui::SetDragDropPayload("PLACE_ACTOR", &payload, sizeof(PlaceActorPayload));
            ImGui::EndDragDropSource();
        }

        if (clicked) {
            // Spawn actor on double-click or just select
            PlaceActorPayload payload;
            payload.type = entry.type;
            payload.name = entry.name;
            payload.spawnPosition = { 0.0f, 0.5f, 0.0f };
            // In a full implementation, we'd add to pending spawns
        }

        ImGui::PopID();
        ImGui::SameLine();
    }

    ImGui::EndChild();  // End actor list
    ImGui::End();  // End Place Actors window

    // ---- Center viewport ----
    ImGui::SetNextWindowPos({ leftPanelWidth + 8, io.DisplaySize.y * 0.06f });
    ImGui::SetNextWindowSize({ viewportWidth, io.DisplaySize.y * 0.88f });
    ImGui::Begin("##Viewport", nullptr,
        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar);

    // viewport toolbar within
    ImGui::SetCursorPos({ 4, 4 });
    if (ImGui::Button("Persp")) { /* ... */ }
    ImGui::SameLine();
    if (ImGui::Button("Lit")) { /* ... */ }
    ImGui::SameLine();
    if (ImGui::Button("Textured")) { /* ... */ }

    // Draw the 3D viewport
    DrawViewport();

    ImGui::End();  // End viewport window

    // ---- Right panel: Outliner + Details ----
    // We'll split the right side into two collapsible panels

    // Outliner
    ImGui::SetNextWindowPos({ leftPanelWidth + viewportWidth + 8, io.DisplaySize.y * 0.06f });
    ImGui::SetNextWindowSize({ rightPanelWidth, io.DisplaySize.y * 0.45f });
    ImGui::Begin("##Outliner", nullptr,
        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_HorizontalScrollbar);

    // Outliner search
    ImGui::SetCursorPosY(4.0f);
    ImGui::PushItemWidth(-16.0f);
    if (ImGui::InputText("##OutlinerSearch", &m_outlinerSearchString, ImGuiInputTextFlags_AutoSelectAll)) {
        // Search handled on draw
    }

    // Outliner list
    ImGui::BeginChild("##OutlinerList", ImVec2(0, -ImGui::GetFontSize() * 12), true);
    DrawOutliner();
    ImGui::EndChild();

    ImGui::End();  // End Outliner window

    // Details
    ImGui::SetNextWindowPos({ leftPanelWidth + viewportWidth + 8, io.DisplaySize.y * 0.53f });
    ImGui::SetNextWindowSize({ rightPanelWidth, io.DisplaySize.y * 0.45f });
    ImGui::Begin("##Details", nullptr,
        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar);

    DrawDetailsPanel();

    ImGui::End();  // End Details window

    // ---- Bottom: Output Log + Status Bar ----

    // Output Log
    ImGui::SetNextWindowPos({ 0, io.DisplaySize.y * 0.94f });
    ImGui::SetNextWindowSize({ totalWidth, io.DisplaySize.y * 0.06f });
    ImGui::Begin("##OutputLog", nullptr,
        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_HorizontalScrollbar);

    DrawOutputLog();
    ImGui::End();

    // Status bar
    ImGui::SetNextWindowPos({ 0, io.DisplaySize.y * 1.0f });
    ImGui::SetNextWindowSize({ totalWidth, 0.0f });  // will be computed
    ImGui::Begin("##StatusBar", nullptr,
        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBringToFrontOnFocus);

    DrawStatusBar();
    ImGui::End();

    // End ImGui frame
    rlImGuiEndDraw();
}

// ------------------------------------------------------------
// Toolbar implementation
// ------------------------------------------------------------

void Engine::EditorUI::Editor::DrawToolbar()
{
    // Toolbar height is small
    ImGui::SetNextWindowPos({ 0, 0 });
    float toolbarHeight = 32.0f;
    ImGui::SetNextWindowSize({ ImGui::GetIO().DisplaySize.x, toolbarHeight });
    ImGui::Begin("##Toolbar", nullptr,
        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_MenuBar);

    // We'll put this inside a menubar-like window, but actually let's use a regular window
    // and position it at the top of the main Draw() function

    ImGui::End();
}

// Actually, let me restructure - the toolbar should be drawn within the main Draw()
// after the menu bar. Let me redo this properly.

// ------------------------------------------------------------
// Menu bar implementation
// ------------------------------------------------------------

void Engine::EditorUI::Editor::DrawMenuBar()
{
    if (ImGui::BeginMainMenuBar()) {
        // --- File menu ---
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("New Scene", "Ctrl+N")) {
                OnMenuSelected(MenuId::FileNew);
            }
            if (ImGui::MenuItem("Open Scene...", "Ctrl+O")) {
                OnMenuSelected(MenuId::FileOpen);
            }
            if (ImGui::MenuItem("Save Scene", "Ctrl+S")) {
                OnMenuSelected(MenuId::FileSave);
            }
            if (ImGui::MenuItem("Save Scene As...")) {
                OnMenuSelected(MenuId::FileSaveAs);
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Exit")) {
                // Exit application
            }
            ImGui::EndMenu();
        }

        // --- Edit menu ---
        if (ImGui::BeginMenu("Edit")) {
            if (ImGui::MenuItem("Undo", "Ctrl+Z")) {
                // Undo
            }
            if (ImGui::MenuItem("Redo", "Ctrl+Y")) {
                // Redo
            }
            ImGui::EndMenu();
        }

        // --- Window menu ---
        if (ImGui::BeginMenu("Window")) {
            if (ImGui::MenuItem("Outliner", nullptr, &m_showOutliner)) {
                // toggle outliner
            }
            if (ImGui::MenuItem("Details", nullptr, &m_showDetails)) {
                // toggle details
            }
            if (ImGui::MenuItem("Content Browser", nullptr, &m_showContentBrowser)) {
                // toggle content browser
            }
            ImGui::EndMenu();
        }

        // --- Tools menu ---
        if (ImGui::BeginMenu("Tools")) {
            if (ImGui::MenuItem("Place Actors")) {
                m_selectionMode = !m_selectionMode;  // toggle place actors mode
            }
            if (ImGui::MenuItem("Blueprints")) {
                // Open blueprint editor
            }
            ImGui::EndMenu();
        }

        // --- Build menu ---
        if (ImGui::BeginMenu("Build")) {
            if (ImGui::MenuItem("Build Selected")) {
                // Build selected actors
            }
            if (ImGui::MenuItem("Build All")) {
                // Build all
            }
            ImGui::EndMenu();
        }

        // --- Platforms menu ---
        if (ImGui::BeginMenu("Platforms")) {
            if (ImGui::MenuItem("PC")) {
                // Set platform to PC
            }
            if (ImGui::MenuItem("Console")) {
                // Set platform to Console
            }
            ImGui::EndMenu();
        }

        // --- Select menu ---
        if (ImGui::BeginMenu("Select")) {
            if (ImGui::MenuItem("None")) {
                // Deselect all
            }
            if (ImGui::MenuItem("All")) {
                // Select all actors
            }
            ImGui::EndMenu();
        }

        // --- Actor menu ---
        if (ImGui::BeginMenu("Actor")) {
            if (ImGui::MenuItem("Spawn", nullptr, false, !m_selectionMode)) {
                // Spawn actor (only when not in selection mode)
            }
            if (ImGui::MenuItem("Delete", "Delete")) {
                // Delete selected actor
            }
            if (ImGui::MenuItem("Properties")) {
                // Show actor properties
            }
            ImGui::EndMenu();
        }

        // --- Help menu ---
        if (ImGui::BeginMenu("Help")) {
            if (ImGui::MenuItem("Contents")) {
                // Open help contents
            }
            if (ImGui::MenuItem("About")) {
                // Show about dialog
            }
            ImGui::EndMenu();
        }

        ImGui::EndMainMenuBar();
    }
}

// ------------------------------------------------------------
// Toolbar button handling
// ------------------------------------------------------------

void Engine::EditorUI::Editor::OnToolbarButton(ToolbarButton button)
{
    switch (button) {
    case ToolbarButton::Save:
        SaveScene("Assets/Scenes/Untitled.scene.json");
        break;
    case ToolbarButton::SelectionMode:
        m_selectionMode = !m_selectionMode;
        break;
    case ToolbarButton::AddActor:
        // Enter actor placement mode
        break;
    case ToolbarButton::Blueprint:
        // Open blueprint editor
        break;
    case ToolbarButton::Play:
        OnScriptPlay();
        break;
    case ToolbarButton::Pause:
        OnScriptPause();
        break;
    case ToolbarButton::Stop:
        OnScriptStop();
        break;
    default:
        break;
    }
}

// ------------------------------------------------------------
// Place Actors panel initialization
// ------------------------------------------------------------

void Engine::EditorUI::Editor::InitializeActorLibrary()
{
    m_actorEntries = GetActorLibrary();
}

// ------------------------------------------------------------
// Search filter for actor entries
// ------------------------------------------------------------

bool Engine::EditorUI::Editor::IsActorInSearch(const ActorEntry& entry) const
{
    if (m_placeActorSearchString.empty()) return true;

    std::string lowerSearch = m_placeActorSearchString;
    std::transform(lowerSearch.begin(), lowerSearch.end(), lowerSearch.begin(), ::tolower);

    std::string lowerName = entry.name;
    std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);

    std::string lowerIcon = entry.icon;
    std::transform(lowerIcon.begin(), lowerIcon.end(), lowerIcon.begin(), ::tolower);

    return lowerName.find(lowerSearch) != std::string::npos ||
        lowerIcon.find(lowerSearch) != std::string::npos;
}

// ------------------------------------------------------------
// World Outliner drawing - Premium Redesigned Version
// ------------------------------------------------------------

void Engine::EditorUI::Editor::DrawOutliner()
{
    auto& actorLibrary = GetActorLibrary();

    // Draw actors from the scene
    const auto& objects = m_app.GetScene().GetObjects();

    // Header bar
    ImGui::PushStyleColor(ImGuiCol_ChildBg, kSecondaryBackground);
    ImGui::BeginChild("OutlinerHeader", ImVec2(0, 32), true);
    
    // Accent bar
    ImGui::GetWindowDrawList()->AddRectFilled(
        ImGui::GetCursorScreenPos(),
        ImVec2(ImGui::GetWindowWidth(), 3.0f),
        kElectricBlue,
        0.0f);
    ImGui::SetCursorPosY(6.0f);
    ImGui::TextColored(kPrimaryText, "Outliner");
    
    // Search bar
    ImGui::SameLine(ImGui::GetWindowWidth() - 180.0f);
    ImGui::PushStyleColor(ImGuiCol_FrameBg, kMatteBlack);
    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, kSecondaryBackground);
    ImGui::PushStyleColor(ImGuiCol_FrameBgActive, kElectricBlue);
    ImGui::SetNextItemWidth(160.0f);
    if (ImGui::InputText("##OutlinerSearch", m_outlinerSearchString, IM_ARRAYSIZE(m_outlinerSearchString),
        ImGuiInputTextFlags_EnterReturnsTrue)) {
        // Search submitted
    }
    ImGui::SameLine(0.0f, 4.0f);
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 4.0f);
    if (ImGui::Button("##ClearSearch", ImVec2(24.0f, 24.0f))) {
        m_outlinerSearchString.clear();
    }
    ImGui::PopStyleColor(3);
    ImGui::SetTooltip("Search actors and components");
    
    ImGui::EndChild();

    // Toolbar with folder/filters
    ImGui::BeginChild("OutlinerToolbar", ImVec2(0, 28), true);
    ImGui::PushStyleColor(ImGuiCol_Button, kSecondaryBackground);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, kElectricBlue);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, kSapphireBlue);
    
    if (ImGui::Button("+##AddActor", ImVec2(56.0f, 22.0f))) {
        ImGui::OpenPopup("AddActorMenu");
    }
    ImGui::SameLine(0.0f, 4.0f);
    
    if (ImGui::BeginPopup("AddActorMenu")) {
        ImGui::PushStyleColor(ImGuiCol_PopupBg, kSecondaryBackground);
        ImGui::PushStyleColor(ImGuiCol_MenuItemBg, kPanelBackground);
        ImGui::PushStyleColor(ImGuiCol_MenuItemBgHovered, kSecondaryBackground);
        ImGui::PushStyleColor(ImGuiCol_MenuItemBgActive, kElectricBlue);
        ImGui::PushStyleColor(ImGuiCol_Text, kPrimaryText);
        
        if (ImGui::MenuItem("Empty Object")) {
            GameObject& object = m_app.GetScene().CreateObject(ObjectType::Empty, "New Object");
            m_app.SelectObject(object.id);
        }
        if (ImGui::MenuItem("Cube")) {
            GameObject& object = m_app.GetScene().CreateObject(ObjectType::Cube, "Cube");
            m_app.SelectObject(object.id);
        }
        if (ImGui::MenuItem("Sphere")) {
            GameObject& object = m_app.GetScene().CreateObject(ObjectType::Sphere, "Sphere");
            m_app.SelectObject(object.id);
        }
        if (ImGui::MenuItem("Plane")) {
            GameObject& object = m_app.GetScene().CreateObject(ObjectType::Plane, "Plane");
            m_app.SelectObject(object.id);
        }
        if (ImGui::MenuItem("Directional Light")) {
            GameObject& object = m_app.GetScene().CreateObject(ObjectType::Empty, "Directional Light");
            object.hasLight = true;
            object.light.type = LightType::Directional;
            m_app.SelectObject(object.id);
        }
        if (ImGui::MenuItem("Camera")) {
            GameObject& object = m_app.GetScene().CreateObject(ObjectType::Empty, "Camera");
            object.hasCamera = true;
            m_app.SelectObject(object.id);
        }
        
        ImGui::PopStyleColor(6);
        ImGui::EndPopup();
    }
    
    // Filter buttons
    ImGui::SameLine(0.0f, 8.0f);
    ImGui::PushStyleColor(ImGuiCol_Button, kSecondaryBackground);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, kSecondaryBackground);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, kElectricBlue);
    if (ImGui::Button("All", m_filter == OutlinerFilter::All ? ImGuiButtonFlags_Pressed : 0)) m_filter = OutlinerFilter::All;
    ImGui::SameLine(0.0f, 4.0f);
    if (ImGui::Button("Selected", m_filter == OutlinerFilter::Selected ? ImGuiButtonFlags_Pressed : 0)) m_filter = OutlinerFilter::Selected;
    ImGui::SameLine(0.0f, 4.0f);
    if (ImGui::Button("Active", m_filter == OutlinerFilter::Active ? ImGuiButtonFlags_Pressed : 0)) m_filter = OutlinerFilter::Active;
    ImGui::PopStyleColor(3);
    
    ImGui::SameLine(0.0f, 8.0f);
    // Tags button
    ImGui::PushStyleColor(ImGuiCol_Button, kSecondaryBackground);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, kSecondaryBackground);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, kElectricBlue);
    if (ImGui::Button("Tags##Outliner", ImVec2(44.0f, 22.0f))) {
        // Toggle tags filter
    }
    ImGui::PopStyleColor(3);
    
    ImGui::EndChild();

    // Main outliner content area with hierarchical tree
    ImGui::PushStyleColor(ImGuiCol_ChildBg, kSecondaryBackground);
    ImGui::BeginChild("OutlinerContent", ImVec2(0, 0), true);
    
    // Build hierarchical scene structure
    // Group objects by parent/child relationships
    struct ObjectEntry {
        int id;
        std::string name;
        ObjectType type;
        int parentId;  // -1 for root-level
        int depth;
        std::vector<int> tagIds;
    };
    
    std::vector<ObjectEntry> entries;
    std::unordered_set<int> rootIds;
    
    // First pass: collect all objects and build hierarchy
    for (const auto& obj : objects) {
        ObjectEntry entry;
        entry.id = obj.id;
        entry.name = obj.name;
        entry.type = obj.type;
        entry.parentId = obj.parentId;
        entry.depth = 0;
        
        // Calculate depth
        int depth = 0;
        int currentId = obj.id;
        while (true) {
            // Find parent
            bool foundParent = false;
            for (const auto& other : objects) {
                if (other.id == currentId && other.parentId != -1) { // has parent
                    // Actually we need to find the parent chain
                }
            }
            // For simplicity, count parent chain from scene
            depth++;
            if (depth > 20) break;  // safety
        }
        entry.depth = depth;
        
        if (entry.parentId == -1) {
            rootIds.insert(obj.id);
        }
        
        entries.push_back(entry);
    }
    
    // Second pass: sort and group by depth
    // Sort by depth, then by name
    std::sort(entries.begin(), entries.end(), [](const ObjectEntry& a, const ObjectEntry& b) {
        if (a.depth != b.depth) return a.depth < b.depth;
        return a.name < b.name;
    });
    
    // Draw entries with tree structure
    for (const auto& entry : entries) {
        // Apply filter
        bool showEntry = true;
        switch (m_filter) {
            case OutlinerFilter::Selected:
                showEntry = m_app.IsObjectSelected(entry.id);
                break;
            case OutlinerFilter::Active:
                showEntry = m_app.IsObjectActive(entry.id);
                break;
            default:
                showEntry = true;
        }
        
        if (!showEntry) continue;
        
        // Calculate indent width
        float indentWidth = entry.depth * 16.0f;
        
        // Draw tree node button
        ImGui::PushID(entry.id);
        
        // Build the display name with type info
        std::string displayName = entry.name;
        if (!entry.type.empty()) {
            displayName += " [" + ObjectTypeName(entry.type) + "]";
        }
        
        // Check if selected
        bool isSelected = m_app.GetSelectedObjectId() == entry.id;
        bool wasSelected = isSelected;
        
        // Tree node flags
        ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_Bullet | 
            ImGuiTreeNodeFlags_FramePadding |
            ImGuiTreeNodeFlags_SpanAvailWidth;
        
        if (isSelected) {
            flags |= ImGuiTreeNodeFlags_DefaultOpen;
        }
        
        // Add tag indicator if needed
        bool hasTags = !entry.tagIds.empty();
        
        // Draw the tree node
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + indentWidth);
        
        // Custom button for tree entry
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));  // Transparent
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.2f, 0.4f, 0.8f, 0.3f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.2f, 0.4f, 0.8f, 0.2f));
        
        bool nodeOpened = ImGui::TreeNodeEx(
            ("node_" + std::to_string(entry.id)).c_str(),
            flags,
            "%s", displayName.c_str());
        
        // Handle selection on click
        if (ImGui::IsItemClicked()) {
            m_app.SelectObject(entry.id);
        }
        
        // Context menu on right click
        if (ImGui::BeginPopupContextItem()) {
            if (ImGui::MenuItem("Select")) {
                m_app.SelectObject(entry.id);
            }
            if (ImGui::MenuItem("Delete")) {
                m_app.GetScene().RemoveObject(entry.id);
            }
            if (ImGui::MenuItem("Rename")) {
                // Set rename state
            }
            if (ImGui::MenuItem("Properties")) {
                m_app.SetSelectedObject(entry.id);
            }
            ImGui::EndPopup();
        }
        
        ImGui::PopStyleColor(3);
        
        // Tag indicators at the end
        if (hasTags) {
            ImGui::SameLine(0.0f, 2.0f);
            for (int i = 0; i < (int)entry.tagIds.size(); i++) {
                ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 4.0f);
                // Draw tag chip
                ImGui::PushStyleColor(ImGuiCol_Button, kElectricBlue);
                ImGui::PushStyleColor(ImGuiCol_Text, kMainBackground);
                if (ImGui::Button(("tag" + std::to_string(i)).c_str(), ImVecSize(20, 14))) {}
                ImGui::PopStyleColor(2);
                if (i < (int)entry.tagIds.size() - 1) ImGui::SameLine();
            }
        }
        
        ImGui::PopID();
        
        if (nodeOpened) {
            // Children will be drawn here in a real implementation
            ImGui::TreePop();
        }
    }
    
    // Add button at bottom
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 4);
    if (ImGui::Button("+ Add Actor", ImVec2(ImGui::GetWindowWidth() - 16, 0))) {
        // Already handled in toolbar
    }
    
    ImGui::EndChild();  // OutlinerContent
    ImGui::PopStyleColor();  // ChildBg
}
        // Open place actors panel
    }
}

// ------------------------------------------------------------
// Details panel drawing
// ------------------------------------------------------------

void Engine::EditorUI::Editor::DrawDetailsPanel()
{
    if (!m_selectedOutlinerActor) {
        ImGui::TextUnformatted("No actor selected");
        return;
    }

    // Search field at top
    ImGui::SetCursorPosY(4.0f);
    ImGui::PushItemWidth(-16.0f);
    ImGui::InputText("##DetailsSearch", &m_detailsSearchString, ImGuiInputTextFlags_AutoSelectAll);

    // Basic object properties
    ImGui::Spacing();
    ImGui::Text("Transform");

    // Position
    ImGui::PushID("pos");
    ImGui::DragFloat3("##Position", &m_selectedOutlinerActor->transform.position.x, 0.1f);
    ImGui::PopID();

    // Rotation
    ImGui::PushID("rot");
    ImGui::DragFloat3("##Rotation", &m_selectedOutlinerActor->transform.rotation.x, 0.1f);
    ImGui::PopID();

    // Scale
    ImGui::PushID("scale");
    ImGui::DragFloat3("##Scale", &m_selectedOutlinerActor->transform.scale.x, 0.1f, 0.01f, 10.0f);
    ImGui::PopID();

    ImGui::Spacing();
    ImGui::Text("Components");

    // Collider
    ImGui::Checkbox("Has Collider", &m_detailsHasCollider);
    if (m_detailsHasCollider) {
        ImGui::DragFloat3("##ColliderCenter", &m_detailsCollider.center.x, 0.1f);
        ImGui::DragFloat3("##ColliderSize", &m_detailsCollider.size.x, 0.1f);
        ImGui::Checkbox("Is Trigger", &m_detailsCollider.isTrigger);
        ImGui::DragFloat("##ColliderRadius", &m_detailsCollider.radius, 0.1f);
        ImGui::DragFloat("##ColliderHeight", &m_detailsCollider.height, 0.1f);
    }

    // Mesh renderer
    ImGui::Checkbox("Has Mesh Renderer", &m_detailsHasMeshRenderer);
    if (m_detailsHasMeshRenderer) {
        // Tint color
        float tint[3] = {
            static_cast<float>(m_detailsMeshRenderer.tint.r) / 255.0f,
            static_cast<float>(m_detailsMeshRenderer.tint.g) / 255.0f,
            static_cast<float>(m_detailsMeshRenderer.tint.b) / 255.0f
        };
        ImGui::ColorEdit3("Tint", tint);
        m_detailsMeshRenderer.tint = Color{(unsigned char)(tint[0] * 255.0f),
                                          (unsigned char)(tint[1] * 255.0f),
                                          (unsigned char)(tint[2] * 255.0f),
                                          m_detailsMeshRenderer.tint.a};
    }

    // Light
    ImGui::Checkbox("Has Light", &m_detailsHasLight);
    if (m_detailsHasLight) {
        // Light type
        const char* lightTypes[] = { "Directional", "Point", "Spot" };
        ImGui::Combo("Light Type", (int*)&m_detailsLight.type, lightTypes, 3);
        ImGui::ColorEdit3("Light Color", (float*)&m_detailsLight.color);
        ImGui::DragFloat("Intensity", &m_detailsLight.intensity, 0.1f);
        ImGui::DragFloat("Range", &m_detailsLight.range, 0.1f);
    }

    // Script
    ImGui::Checkbox("Has Script", &m_detailsHasScript);
    if (m_detailsHasScript) {
        // Show script source preview (first line)
        ImGui::TextUnformatted("Script source available");
    }
}

// ------------------------------------------------------------
// Content Browser - Premium Redesigned Version
// ------------------------------------------------------------

// Content browser entry type
enum class ContentBrowserItemType {
    Folder,
    Texture,
    Model,
    Prefab,
    Script,
    Audio,
    Scene,
    Unknown
};

// Content browser entry data structure
struct ContentBrowserEntry {
    std::string name;
    std::string path;
    ContentBrowserItemType type;
    bool isSelected = false;
    bool isFolder = false;
    std::string thumbnailPath;  // Preview thumbnail
    std::vector<std::string> tags;
};

// Convert object type to content browser item type
static ContentBrowserItemType ObjectTypeToContentBrowserType(ObjectType type) {
    switch (type) {
        case ObjectType::Empty: return ContentBrowserItemType::Unknown;
        default: return ContentBrowserItemType::Unknown;
    }
}

// Get initial content browser assets (placeholder - would load from actual filesystem)
static std::vector<ContentBrowserEntry> GetInitialContentBrowserAssets() {
    std::vector<ContentBrowserEntry> assets;
    
    // Root folders
    assets.push_back({"Scenes", "scenes", ContentBrowserItemType::Folder, true, true});
    assets.push_back({"Materials", "materials", ContentBrowserItemType::Folder, true, true});
    assets.push_back({"Models", "models", ContentBrowserItemType::Folder, true, true});
    assets.push_back({"Prefabs", "prefabs", ContentBrowserItemType::Folder, true, true});
    assets.push_back({"Textures", "textures", ContentBrowserItemType::Folder, true, true});
    assets.push_back({"Audio", "audio", ContentBrowserItemType::Folder, true, true});
    
    // Sample assets
    assets.push_back({"SampleScene", "scenes/SampleScene", ContentBrowserItemType::Scene, false, false});
    assets.push_back({"WoodTexture", "textures/Wood", ContentBrowserItemType::Texture, false, false});
    assets.push_back({"CubeModel", "models/Cube", ContentBrowserItemType::Model, false, false});
    assets.push_back({"TestPrefab", "prefabs/Test", ContentBrowserItemType::Prefab, false, false});
    assets.push_back({"GrassAudio", "audio/Grass", ContentBrowserItemType::Audio, false, false});
    assets.push_back({"DefaultScript", "scripts/Default", ContentBrowserItemType::Script, false, false});
    
    return assets;
}

// Get icon color for item type
static ImVec4 GetItemTypeColor(ContentBrowserItemType type) {
    switch (type) {
        case ContentBrowserItemType::Folder: return ImVec4(0.4f, 0.6f, 0.8f, 1.0f);
        case ContentBrowserItemType::Texture: return ImVec4(0.9f, 0.7f, 0.3f, 1.0f);
        case ContentBrowserItemType::Model: return ImVec4(0.5f, 0.8f, 0.5f, 1.0f);
        case ContentBrowserItemType::Prefab: return ImVec4(0.8f, 0.5f, 0.9f, 1.0f);
        case ContentBrowserItemType::Audio: return ImVec4(0.5f, 0.8f, 0.9f, 1.0f);
        case ContentBrowserItemType::Scene: return ImVec4(0.9f, 0.6f, 0.2f, 1.0f);
        default: return ImVec4(0.7f, 0.7f, 0.7f, 1.0f);
    }
}

// Draw tag chip
static void DrawTagChip(const std::string& tag, bool selected) {
    ImGui::PushStyleColor(ImGuiCol_Button, selected ? kElectricBlue : kSecondaryBackground);
    ImGui::PushStyleColor(ImGuiCol_Text, selected ? kMainBackground : kPrimaryText);
    ImGui::Button(tag.c_str(), ImVec2(ImGui::CalcTextSize(tag.c_str).x + 8, 0));
    ImGui::PopStyleColor(2);
}

// Draw premium Content Browser
void Engine::EditorUI::Editor::DrawContentBrowser()
{
    // Header bar
    ImGui::PushStyleColor(ImGuiCol_ChildBg, kSecondaryBackground);
    ImGui::BeginChild("ContentBrowserHeader", ImVec2(0, 32), true);
    ImGui::GetWindowDrawList()->AddRectFilled(
        ImGui::GetCursorScreenPos(),
        ImVec2(ImGui::GetWindowWidth(), 3.0f),
        kElectricBlue,
        0.0f);
    ImGui::SetCursorPosY(6.0f);
    ImGui::TextColored(kPrimaryText, "Content Browser");
    
    // Search bar
    ImGui::SameLine(ImGui::GetWindowWidth() - 200.0f);
    ImGui::PushStyleColor(ImGuiCol_FrameBg, kMatteBlack);
    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, kSecondaryBackground);
    ImGui::PushStyleColor(ImGuiCol_FrameBgActive, kElectricBlue);
    ImGui::SetNextItemWidth(180.0f);
    static std::string searchString;
    if (ImGui::InputText("##CBSearch", searchString.data(), searchString.size() + 1,
        ImGuiInputTextFlags_EnterReturnsTrue)) {
        // Search submitted
    }
    ImGui::SameLine(0.0f, 4.0f);
    if (ImGui::Button("##ClearCBSearch", ImVec2(24, 24))) {
        searchString.clear();
    }
    ImGui::PopStyleColor(3);
    ImGui::SetTooltip("Search by name or type");
    
    // View mode toggle
    ImGui::SameLine(ImGui::GetWindowWidth() - 120.0f);
    ImGui::PushStyleColor(ImGuiCol_Button, kSecondaryBackground);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, kElectricBlue);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, kSapphireBlue);
    if (ImGui::Button("List##ViewMode", ImVec2(50, 22))) {}
    ImGui::SameLine(0.0f, 4.0f);
    if (ImGui::Button("Grid##ViewMode", ImVec2(50, 22))) {}
    ImGui::PopStyleColor(3);
    
    ImGui::EndChild();

    // Main content area
    ImGui::PushStyleColor(ImGuiCol_ChildBg, kSecondaryBackground);
    ImGui::BeginChild("ContentBrowserContent", ImVec2(0, 0), true);
    
    // Get entries
    auto entries = GetInitialContentBrowserAssets();
    
    // Apply search filter
    if (!searchString.empty()) {
        std::string lowerSearch = searchString;
        std::transform(lowerSearch.begin(), lowerSearch.end(), lowerSearch.begin(), ::tolower);
        
        std::vector<ContentBrowserEntry> filtered;
        for (const auto& entry : entries) {
            std::string lowerName = entry.name;
            std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);
            if (lowerName.find(lowerSearch) != std::string::npos) {
                filtered.push_back(entry);
            }
        }
        entries = std::move(filtered);
    }
    
    // Calculate grid layout
    const float availableWidth = ImGui::GetWindowWidth() - 16.0f;
    const float itemWidth = (availableWidth - 24.0f) / 4.0f;  // 4 columns
    const float itemHeight = itemWidth * 1.2f;  // Aspect ratio
    
    // Draw entries in grid
    for (int i = 0; i < (int)entries.size(); i++) {
        const auto& entry = entries[i];
        
        // Calculate position
        int column = i % 4;
        int row = i / 4;
        ImGui::SetCursorPosX(ImGui::GetCursorStartPos().x + column * (itemWidth + 8.0f));
        ImGui::SetCursorPosY(ImGui::GetCursorStartPos().y + row * (itemHeight + 8.0f));
        
        // Skip if beyond window height (simple scroll handling)
        if (ImGui::GetCursorPos().y > ImGui::GetIO().DisplaySize.y - 100) break;
        
        // Draw item frame
        ImGui::PushID(entry.name.c_str());
        
        // Item background
        ImGui::PushStyleColor(ImGuiCol_Button, kSecondaryBackground);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, kElectricBlue);
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, kSapphireBlue);
        
        // Draw thumbnail or type icon
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 8.0f);
        
        // Draw type icon colored box
        ImVec4 iconColor = GetItemTypeColor(entry.type);
        ImGui::GetWindowDrawList()->AddRectFilled(
            ImGui::GetCursorScreenPos(),
            ImVec2(itemWidth - 16, itemWidth - 16),
            IM_COL32(
                (int)(iconColor.x * 255),
                (int)(iconColor.y * 255),
                (int)(iconColor.z * 255),
                255));
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 4.0f);
        
        // Draw name
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + itemWidth - 4.0f - ImGui::GetTextLineHeight());
        ImGui::TextColored(kPrimaryText, "%s", entry.name.c_str());
        
        // Drag source for assets
        if (ImGui::BeginDragDropSource(ImGuiDragDropSourceFlags_None)) {
            // Set payload with asset data
            ImGui::SetDragDropPayload("CONTENT_BROWSER_ITEM", entry.name.c_str(), entry.name.size() + 1);
            // Visual feedback
            ImGui::Image((void*)ImGui::GetDefaultFontTextureId(), ImVec2(32, 32));
            ImGui::EndDragDropSource();
        }
        
        // Context menu on right click
        if (ImGui::BeginPopupContextItem()) {
            if (ImGui::MenuItem("Select")) {
                entry.isSelected = true;
                m_selectedContentBrowserEntry = entry;
            }
            if (entry.isFolder && ImGui::MenuItem("Open Folder")) {}
            if (ImGui::MenuItem("Rename")) {}
            if (ImGui::MenuItem("Delete")) {}
            ImGui::EndPopup();
        }
        
        // Drop target
        if (ImGui::BeginDragDropTarget()) {
            if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("CONTENT_BROWSER_ITEM")) {
                // Handle drag drop
            }
            ImGui::EndDragDropTarget();
        }
        
        ImGui::PopStyleColor(3);
        ImGui::PopID();
        
        // If we've drawn a full row, advance cursor
        if (column == 3) {
            ImGui::SetCursorPosX(ImGui::GetCursorStartPos().x);
            ImGui::SetCursorPosY(ImGui::GetCursorPos().y + itemHeight + 8.0f);
        }
    }
    
    ImGui::EndChild();  // ContentBrowserContent
    ImGui::PopStyleColor();  // ChildBg
}

// ------------------------------------------------------------
// Output Log
// ------------------------------------------------------------

void Engine::EditorUI::Editor::AddLog(const std::string& message, LogEntry::Type type)
{
    LogEntry entry;
    entry.message = message;
    auto now = std::chrono::system_clock::now();
    auto time_t_now = std::chrono::system_clock::to_time_t(now);
    char buf[64];
    std::strftime(buf, sizeof(buf), "%H:%M:%S", std::localtime(&time_t_now));
    entry.time = buf;
    entry.type = type;
    m_outputLog.push_back(entry);

    // Keep log size manageable
    if (m_outputLog.size() > 1000) {
        m_outputLog.erase(m_outputLog.begin(), m_outputLog.size() - 1000);
    }
}

void Engine::EditorUI::Editor::DrawOutputLog()
{
    // Header
    ImGui::TextUnformatted("Output Log");
    ImGui::Separator();

    // Scrollable log area
    ImGui::BeginChild("##LogOutput", ImVec2(0, 0), true);

    for (const auto& entry : m_outputLog) {
        // Color code based on type
        ImVec4 color = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);  // white default
        switch (entry.type) {
        case LogEntry::Type::Warning:
            color = ImVec4(1.0f, 0.8f, 0.0f, 1.0f);  // orange
            break;
        case LogEntry::Type::Error:
            color = ImVec4(1.0f, 0.0f, 0.0f, 1.0f);  // red
            break;
        case LogEntry::Type::Success:
            color = ImVec4(0.0f, 0.8f, 0.0f, 1.0f);  // green
            break;
        }

        ImGui::PushStyleColor(ImGuiCol_Text, color);
        ImGui::TextUnformatted(("%s [%s] %s").c_str(), entry.time.c_str(),
            entry.type == LogEntry::Type::Error ? "Error" :
            entry.type == LogEntry::Type::Warning ? "Warning" : "Log",
            entry.message.c_str());
        ImGui::PopStyleColor();
    }

    // Scroll to bottom
    ImGui::SetScrollHereY(1.0f);
    ImGui::EndChild();

    // Console input at bottom
    ImGui::SetCursorPos({ ImGui::GetCursorPos().x, ImGui::GetWindowHeight() - 24 });
    ImGui::PushItemWidth(-16.0f);
    if (ImGui::InputText("##ConsoleInput", &m_consoleInput, ImGuiInputFlags_EnterReturnsFocus)) {
        // Execute console command
        AddLog("Executed: " + m_consoleInput, LogEntry::Type::Log);
        m_consoleInput.clear();
    }
    ImGui::SameLine();
    if (ImGui::Button("Enter", ImVec2(50, 0))) {
        AddLog("Executed: " + m_consoleInput, LogEntry::Type::Log);
        m_consoleInput.clear();
    }
}

// ------------------------------------------------------------
// Status bar
// ------------------------------------------------------------

void Engine::EditorUI::Editor::DrawStatusBar()
{
    ImGui::Text("Content Drawer");
    ImGui::SameLine();
    ImGui::SetItemTooltip("F3");

    ImGui::SameLine();
    ImGui::Text("Cmd");
    ImGui::SameLine();

    ImGui::Text("Derived Data");
    ImGui::SameLine();

    ImGui::Text("All Saved");
    ImGui::SameLine();

    // Revision control
    if (ImGui::BeginPopupContextItem()) {
        if (ImGui::MenuItem("Git")) { /* ... */ }
        if (ImGui::MenuItem("Perforce")) { /* ... */ }
        ImGui::EndPopup();
    }
    ImGui::Text("Revision");
    ImGui::SameLine();
    if (ImGui::SmallButton("...")) {
        ImGui::OpenPopup("RevisionControl");
    }
}

// ------------------------------------------------------------
// Viewport drawing
// ------------------------------------------------------------

void Engine::EditorUI::Editor::DrawViewport()
{
    ImGuiIO& io = ImGui::GetIO();

    // Get the draw list for 3D-like rendering
    ImDrawList* drawList = ImGui::GetWindowDrawList();

    // Get viewport area
    ImVec2 viewportPos = ImGui::GetCursorScreenPos();
    ImVec2 viewportSize = ImVec2(ImGui::GetWindowWidth() - 8, ImGui::GetWindowHeight() - 8);

    // Clear area with dark color
    drawList->AddRectFilled(
        ImVec2(viewportPos.x, viewportPos.y),
        ImVec2(viewportPos.x + viewportSize.x, viewportPos.y + viewportSize.y),
        IM_COL32(30, 30, 30, 255));  // dark charcoal

    // Draw grid floor pattern
    if (m_viewportShowGrid) {
        DrawViewportGrid(drawList, viewportPos, viewportSize);
    }

    // Draw sky (background gradient)
    DrawViewportSky(drawList, viewportPos, viewportSize);

    // Draw ground plane
    DrawViewportGround(drawList, viewportPos, viewportSize);

    // Draw existing actors in the scene
    DrawSceneActors(drawList, viewportPos, viewportSize);

    // Handle camera input
    HandleViewportInput(io.MousePos.x, io.MousePos.y, io.MouseDown[0]);

    // Draw gizmo if enabled
    if (m_viewportGizmoMode >= 0) {
        DrawViewportGizmo(drawList, viewportPos, viewportSize);
    }

    // Draw camera indicator
    DrawViewportCameraIndicator(drawList, viewportPos, viewportSize);
}

void Engine::EditorUI::Editor::DrawViewportGrid(ImDrawList* drawList, ImVec2 viewportPos, ImVec2 viewportSize)
{
    // Draw grid lines on the floor
    float gridSize = m_viewportGridSize;
    int gridCount = (int)(std::min(viewportSize.x, viewportSize.y) / gridSize);

    ImU32 gridColor = IM_COL32(50, 50, 50, 255);  // dim gray

    for (int i = -gridCount; i <= gridCount; ++i) {
        float pos = i * gridSize;

        // Vertical lines
        if (pos >= -viewportSize.x / 2 && pos <= viewportSize.x / 2) {
            drawList->AddLine(
                ImVec2(viewportPos.x + viewportSize.x / 2 + pos, viewportPos.y),
                ImVec2(viewportPos.x + viewportSize.x / 2 + pos, viewportPos.y + viewportSize.y),
                gridColor);
        }

        // Horizontal lines
        if (pos >= -viewportSize.y / 2 && pos <= viewportSize.y / 2) {
            drawList->AddLine(
                ImVec2(viewportPos.x, viewportPos.y + viewportSize.y / 2 + pos),
                ImVec2(viewportPos.x + viewportSize.x, viewportPos.y + viewportSize.y + pos),
                gridColor);
        }
    }
}

void Engine::EditorUI::Editor::DrawViewportSky(ImDrawList* drawList, ImVec2 viewportPos, ImVec2 viewportSize)
{
    // Draw a sky gradient - darker at top, lighter at bottom
    ImU32 topColor = IM_COL32(20, 30, 60, 255);  // dark blue-gray
    ImU32 bottomColor = IM_COL32(40, 50, 80, 255);  // lighter blue-gray

    // Fill the top portion with darker color
    float skyHeight = viewportSize.y * 0.55f;
    drawList->AddRectFilled(
        ImVec2(viewportPos.x, viewportPos.y),
        ImVec2(viewportPos.x + viewportSize.x, viewportPos.y + skyHeight),
        topColor);

    // Fill the bottom portion with lighter color
    drawList->AddRectFilled(
        ImVec2(viewportPos.x, viewportPos.y + skyHeight),
        ImVec2(viewportPos.x + viewportSize.x, viewportPos.y + viewportSize.y),
        bottomColor);
}

void Engine::EditorUI::Editor::DrawViewportGround(ImDrawList* drawList, ImVec2 viewportPos, ImVec2 viewportSize)
{
    // Draw a simple floor plane at Y=0
    float floorY = 0.0f;

    // Convert world Y to screen space (simplified)
    // In a real engine, we'd use the projection matrix
    // For now, just draw a large rectangle in the lower portion

    ImU32 floorColor = IM_COL32(40, 40, 40, 255);

    // Draw floor as a large rectangle
    drawList->AddRectFilled(
        ImVec2(viewportPos.x, viewportPos.y + viewportSize.y * 0.6f),
        ImVec2(viewportPos.x + viewportSize.x, viewportPos.y + viewportSize.y),
        floorColor);
}

void Engine::EditorUI::Editor::DrawSceneActors(ImDrawList* drawList, ImVec2 viewportPos, ImVec2 viewportSize)
{
    // Draw simple 3D representations of scene actors as 2D projections
    // In a real engine, we'd project 3D world positions to screen space

    const auto& objects = m_app.GetScene().GetObjects();

    for (const auto& obj : objects) {
        // Only draw a few objects for demo; in reality we'd project all
        if (obj.type == Engine::ObjectType::Cube) {
            // Draw cube as a wireframe square in the center area
            // Position based on object's transform (simplified)
            Vector3 pos = obj.transform.position;

            // Simple projection: just use position as-is for demo
            float screenX = viewportPos.x + viewportSize.x / 2 + pos.x * 20.0f;
            float screenY = viewportPos.y + viewportSize.y * 0.6f - pos.z * 20.0f;

            // Clamp to viewport
            if (screenX >= viewportPos.x && screenX <= viewportPos.x + viewportSize.x &&
                screenY >= viewportPos.y && screenY <= viewportPos.y + viewportSize.y) {

                // Draw cube as a square with slight perspective
                ImU32 cubeColor = IM_COL32(100, 150, 220, 255);
                if (obj.id == m_app.GetSelectedObjectId()) {
                    cubeColor = IM_COL32(200, 255, 150, 255);  // highlight selected
                }

                // Draw wireframe cube
                int size = 12;
                drawList->AddRectFilled(
                    ImVec2(screenX - size, screenY - size),
                    ImVec2(screenX + size, screenY + size),
                    IM_COL32(0, 0, 0, 255));  // fill black
                drawList->AddRect(
                    ImVec2(screenX - size, screenY - size),
                    ImVec2(screenX + size, screenY + size),
                    cubeColor, 0.0f, ImDrawCornerFlags_None, 2.0f);
            }
        }
        else if (obj.type == Engine::ObjectType::Sphere) {
            // Draw sphere as a small circle
            Vector3 pos = obj.transform.position;
            float screenX = viewportPos.x + viewportSize.x / 2 + pos.x * 20.0f;
            float screenY = viewportPos.y + viewportSize.y * 0.6f - pos.z * 20.0f;

            if (screenX >= viewportPos.x && screenX <= viewportPos.x + viewportSize.x &&
                screenY >= viewportPos.y && screenY <= viewportPos.y + viewportSize.y) {

                ImU32 sphereColor = IM_COL32(255, 150, 100, 255);
                if (obj.id == m_app.GetSelectedObjectId()) {
                    sphereColor = IM_COL32(255, 255, 150, 255);
                }

                int radius = 8;
                drawList->AddCircleFilled(
                    ImVec2(screenX, screenY), radius, IM_COL32(0, 0, 0, 255));
                drawList->AddCircle(
                    ImVec2(screenX, screenY), radius, sphereColor);
            }
        }
        else if (obj.type == Engine::ObjectType::Plane) {
            // Draw plane as a large rectangle
            Vector3 pos = obj.transform.position;
            float screenX = viewportPos.x + viewportSize.x / 2 + pos.x * 15.0f;
            float screenY = viewportPos.y + viewportSize.y * 0.6f - pos.z * 15.0f;

            if (screenX >= viewportPos.x && screenX <= viewportPos.x + viewportSize.x) {
                ImU32 planeColor = IM_COL32(80, 80, 80, 255);
                if (obj.id == m_app.GetSelectedObjectId()) {
                    planeColor = IM_COL32(150, 200, 255, 255);
                }

                int width = 60, length = 30;
                drawList->AddRectFilled(
                    ImVec2(screenX - width, screenY - length),
                    ImVec2(screenX + width, screenY + length),
                    planeColor);
                drawList->AddRect(
                    ImVec2(screenX - width, screenY - length),
                    ImVec2(screenX + width, screenY + length),
                    IM_COL32(150, 150, 150, 255), 0.0f, ImDrawCornerFlags_None, 1.0f);
            }
        }
    }
}

void Engine::EditorUI::Editor::DrawViewportCameraIndicator(ImDrawList* drawList, ImVec2 viewportPos, ImVec2 viewportSize)
{
    // Draw a small triangle indicating camera position
    ImU32 color = IM_COL32(255, 255, 255, 200);

    // Camera position in screen space (rough approximation)
    float camX = viewportPos.x + 20.0f;
    float camY = viewportPos.y + 20.0f;

    // Draw camera icon (triangle pointing into viewport)
    ImVec2 points[3] = {
        ImVec2(camX, camY),
        ImVec2(camX - 8, camY + 12),
        ImVec2(camX + 8, camY + 12)
    };
    drawList->AddTriangleFilled(points[0], points[1], points[2], color);
    drawList->AddTriangle(points[0], points[1], points[2], color, 1.0f);
}

void Engine::EditorUI::Editor::DrawViewportGizmo(ImDrawList* drawList, ImVec2 viewportPos, ImVec2 viewportSize)
{
    // Simple gizmo drawing - arrows for translate/rotate/scale
    // In a full implementation, this would be interactive

    ImU32 gizmoColor = IM_COL32(200, 200, 200, 255);

    if (m_viewportGizmoMode == 0) {
        // Translate mode - show move arrows
        float centerX = viewportPos.x + viewportSize.x / 2;
        float centerY = viewportPos.y + viewportSize.y * 0.6f;

        // X arrow (red)
        drawList->AddLine(
            ImVec2(centerX - 10, centerY),
            ImVec2(centerX + 10, centerY),
            IM_COL32(200, 50, 50, 255));
        drawList->AddLine(
            ImVec2(centerX - 8, centerY - 4),
            ImVec2(centerX - 3, centerY + 4),
            IM_COL32(200, 50, 50, 255));
        drawList->AddLine(
            ImVec2(centerX + 8, centerY - 4),
            ImVec2(centerX + 3, centerY + 4),
            IM_COL32(200, 50, 50, 255));

        // Y arrow (green)
        drawList->AddLine(
            ImVec2(centerX, centerY - 10),
            ImVec2(centerX, centerY + 10),
            IM_COL32(50, 200, 50, 255));
        drawList->AddLine(
            ImVec2(centerX - 4, centerY - 8),
            ImVec2(centerX + 4, centerY - 3),
            IM_COL32(50, 200, 50, 255));
        drawList->AddLine(
            ImVec2(centerX - 4, centerY + 8),
            ImVec2(centerX + 4, centerY + 3),
            IM_COL32(50, 200, 50, 255));

        // Z arrow (blue) - dash line for distinction
        drawList->AddLine(
            ImVec2(centerX - 5, centerY - 5),
            ImVec2(centerX + 5, centerY + 5),
            IM_COL32(50, 50, 200, 255), 2.0f);  // dashed visually
    }
    else if (m_viewportGizmoMode == 1) {
        // Rotate mode - show rotation arcs (simplified)
        // ... would draw rotation handles
    }
    else if (m_viewportGizmoMode == 2) {
        // Scale mode - show scale grips
        // ... would draw scale handles
    }
}

// ------------------------------------------------------------
// Viewport input handling
// ------------------------------------------------------------

void Engine::EditorUI::Editor::HandleViewportInput(int x, int y, bool pressed)
{
    // Mouse hover detection and basic navigation
    // In a full implementation, this would handle:
    // - Arcball camera controls
    // - Object selection on click
    // - Gizmo manipulation
    // - Mouse wheel zoom

    // For now, just track mouse position
    m_viewportMousePos = { (float)x, (float)y };
}

void Engine::EditorUI::Editor::UpdateViewportCamera(float deltaTime)
{
    // Camera update logic
    // Would handle panning, zooming, orbiting based on input
}

// ------------------------------------------------------------
// Actor management
// ------------------------------------------------------------

std::uint64_t Engine::EditorUI::Editor::SpawnActor(ActorType type, const std::string& name, const Vector3& position)
{
    // Create a new GameObject in the scene
    GameObject object;
    object.id = m_app.GetScene().GetNextId++;
    object.name = name;
    object.type = type;
    object.transform.position = position;
    object.transform.rotation = { 0.0f, 0.0f, 0.0f };
    object.transform.scale = { 1.0f, 1.0f, 1.0f };
    object.hasMeshRenderer = (type == ActorType::Cube || type == ActorType::Sphere);
    object.hasCollider = (type == ActorType::Cube || type == ActorType::Sphere || type == ActorType::TriggerBox || type == ActorType::TriggerSphere);

    // Add default components based on type
    switch (type) {
    case ActorType::Cube:
        object.meshRenderer.enabled = true;
        object.meshRenderer.tint = Color{ 120, 155, 190, 255 };
        break;
    case ActorType::Sphere:
        object.meshRenderer.enabled = true;
        object.meshRenderer.tint = Color{ 255, 150, 100, 255 };
        break;
    case ActorType::PointLight:
        object.hasLight = true;
        object.light.type = Engine::LightType::Point;
        object.light.color = Color{ 255, 255, 255, 255 };
        object.light.intensity = 1.0f;
        object.light.range = 20.0f;
        break;
    case ActorType::DirectionalLight:
        object.hasLight = true;
        object.light.type = Engine::LightType::Directional;
        object.light.color = Color{ 255, 255, 255, 255 };
        object.light.intensity = 1.0f;
        break;
    case ActorType::PlayerStart:
        // No special components needed beyond basic transform
        break;
    case ActorType::TriggerBox:
        object.hasCollider = true;
        object.collider.shape = Engine::ColliderShape::Box;
        object.collider.size = { 4.0f, 4.0f, 4.0f };
        object.collider.isTrigger = true;
        break;
    case ActorType::TriggerSphere:
        object.hasCollider = true;
        object.collider.shape = Engine::ColliderShape::Sphere;
        object.collider.radius = 3.0f;
        object.collider.isTrigger = true;
        break;
    default:
        break;
    }

    // Create the object in the scene
    m_app.GetScene().CreateObject(type, name);

    // Also add the GameObject data
    // Note: CreateObject already adds, but we need to set properties
    auto& createdObj = m_app.GetScene().GetObjects().back();
    // Copy properties from our temporary object
    // (In a real implementation, CreateObject would handle this)

    return createdObj.id;
}

void Engine::EditorUI::Editor::RemoveActor(std::uint64_t id)
{
    m_app.GetScene().RemoveObject(id);
    AddLog("Actor removed: ID " + std::to_string(id));
}

Engine::GameObject* Engine::EditorUI::Editor::FindActorById(std::uint64_t id)
{
    // Find actor in scene
    for (auto& obj : m_app.GetScene().GetObjects()) {
        if (obj.id == id) return &obj;
    }
    return nullptr;
}

// ------------------------------------------------------------
// Script lifecycle handlers
// ------------------------------------------------------------

void Engine::EditorUI::Editor::OnScriptPlay()
{
    m_isPlaying = true;
    m_isPaused = false;
    AddLog("Play mode started.");

    // Initialize script runtime
    // In a real implementation:
    // m_scriptRuntime = std::make_unique<ScriptRuntime>(...);
}

void Engine::EditorUI::Editor::OnScriptPause()
{
    m_isPaused = true;
    m_isPlaying = false;
    AddLog("Play mode paused.");
}

void Engine::EditorUI::Editor::OnScriptStop()
{
    m_isPlaying = false;
    m_isPaused = false;
    AddLog("Play mode stopped.");
    // Clean up script runtime
}

// ------------------------------------------------------------
// Scene event handlers
// ------------------------------------------------------------

void Engine::EditorUI::Editor::OnSceneClick(std::uint64_t objectId)
{
    // Deselect all, then select clicked object
    m_app.SelectObject(objectId);
}

void Engine::EditorUI::Editor::OnActorSelect(std::uint64_t actorId, bool selected)
{
    // Handle actor selection
    if (selected) {
        AddLog("Selected actor: " + std::to_string(actorId));
    }
}

// ------------------------------------------------------------
// Menu event handlers
// ------------------------------------------------------------

void Engine::EditorUI::Editor::OnMenuSelected(MenuId id)
{
    switch (id) {
    case MenuId::FileNew:
        // Create new scene
        AddLog("New scene created.");
        break;
    case MenuId::FileOpen:
        // Open scene dialog
        AddLog("Open scene dialog.");
        break;
    case MenuId::FileSave:
        // Save current scene
        AddLog("Scene saved.");
        break;
    case MenuId::FileSaveAs:
        // Save scene as
        AddLog("Save scene as dialog.");
        break;
    case MenuId::FileExit:
        // Exit application
        break;
    case MenuId::EditUndo:
        // Undo last action
        AddLog("Undo performed.");
        break;
    case MenuId::EditRedo:
        // Redo last action
        AddLog("Redo performed.");
        break;
    case MenuId::WindowOutliner:
        m_showOutliner = !m_showOutliner;
        break;
    case MenuId::WindowDetails:
        m_showDetails = !m_showDetails;
        break;
    case MenuId::WindowContentBrowser:
        m_showContentBrowser = !m_showContentBrowser;
        break;
    case MenuId::ToolsPlaceActors:
        m_selectionMode = !m_selectionMode;
        break;
    case MenuId::BuildSelected:
        // Build selected actors
        AddLog("Building selected actors.");
        break;
    case MenuId::BuildAll:
        // Build all
        AddLog("Building all actors.");
        break;
    case MenuId::PlatformsPC:
        // Set platform to PC
        AddLog("Platform set to PC.");
        break;
    case MenuId::PlatformsConsole:
        // Set platform to Console
        AddLog("Platform set to Console.");
        break;
    case MenuId::SelectNone:
        // Deselect all
        AddLog("Deselected all actors.");
        break;
    case MenuId::SelectAll:
        // Select all actors
        AddLog("Selected all actors.");
        break;
    case MenuId::ActorSpawn:
        // Spawn actor (toggle place mode)
        break;
    case MenuId::ActorDelete:
        // Delete selected actor
        break;
    case MenuId::ActorProperties:
        // Show properties
        break;
    case MenuId::HelpContents:
        // Open help
        AddLog("Help contents opened.");
        break;
    case MenuId::HelpAbout:
        // Show about
        AddLog("About dialog opened.");
        break;
    default:
        break;
    }
}

// ------------------------------------------------------------
// Integration with Application class
// ------------------------------------------------------------

// In Application.cpp, we need to add editor member and call editor.Draw()

// Example changes to Application.h:
/*
#include "Engine/EditorUI/EditorUI.h"

namespace Engine {
class Application {
public:
    Application();
    ~Application();
    void Run();
    // ...
private:
    EditorUI::Editor m_editor;
    // ...
};
}
*/

// Example changes to Application.cpp:
/*
Application::Application() {
    // ... existing init code ...
    m_editor = EditorUI::Editor(*this);
}

void Application::Run() {
    // ... existing code ...
    while (!WindowShouldClose()) {
        // ... existing frame code ...
        m_editor.Draw();
        // ... existing frame end code ...
    }
}
*/