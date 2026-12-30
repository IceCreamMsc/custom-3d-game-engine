#include "Engine/EditorUI/IconManager.h"

#include "imgui.h"

#include <raylib.h>
#include <filesystem>
#include <algorithm>
#include <iostream>

namespace Engine::EditorUI {

IconManager::IconManager()
    : m_basePath("Assets/Editor/Icons")
{
    // Initialize placeholder entry
    m_placeholder.name = "placeholder";
    m_placeholder.category = IconCategory::Toolbar;
    m_placeholder.textureId = nullptr;
    m_placeholder.size = ImVec2(0.0f, 0.0f);
    m_placeholder.loaded = false;
}

IconManager::~IconManager() {
    Shutdown();
}

IconManager& IconManager::GetInstance() {
    static IconManager instance;
    return instance;
}

void IconManager::Initialize() {
    // Set up base path relative to the working directory
    // The actual path resolution will happen per-platform in LoadIcon
    m_basePath = std::filesystem::current_path().string() + "/Assets/Editor/Icons";
}

void IconManager::Shutdown() {
    for (auto& pair : m_icons) {
        if (pair.second.textureId) {
            UnloadTexture((Texture2D)(uintptr_t)pair.second.textureId);
        }
    }
    m_icons.clear();
}

bool IconManager::LoadIcon(IconName name, IconCategory category) {
    std::string key = std::to_string(static_cast<int>(category)) + ":" + std::to_string(static_cast<int>(name));

    // Return early if already loaded
    if (m_icons.find(key) != m_icons.end() && m_icons[key].loaded) {
        return true;
    }

    // Try to load from file
    std::string filename = IconNameToFilename(name);
    std::string filepath = m_basePath + "/" + IconCategoryToDir(category) + "/" + filename + ".png";

    // Also try .svg if png not found (raylib can't load svg directly, we'd need a converter)
    // For now, just try png
    if (std::filesystem::exists(filepath)) {
        Texture2D tex = LoadTexture(filepath.c_str());
        if (tex.id != 0) {
            SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);

            IconEntry entry;
            entry.name = std::string(IconNameToString(name));
            entry.category = category;
            entry.textureId = (ImTextureID)(uintptr_t)tex.id;
            entry.size = ImVec2(static_cast<float>(tex.width), static_cast<float>(tex.height));
            entry.loaded = true;

            m_icons[key] = std::move(entry);
            return true;
        }
    }

    // Fallback: create a minimal placeholder texture
    // Create a 16x16 texture with the category color
    unsigned char placeholderData[16 * 16 * 4] = { 0 };
    // Color by category
    ImVec4 col = ImVec4(0.5f, 0.5f, 0.5f, 1.0f); // gray placeholder
    switch (static_cast<int>(category)) {
    case static_cast<int>(IconCategory::Toolbar): col = { 0.12f, 0.12f, 0.12f, 1.0f }; break;
    case static_cast<int>(IconCategory::Objects): col = { 0.14f, 0.14f, 0.14f, 1.0f }; break;
    case static_cast<int>(IconCategory::Components): col = { 0.15f, 0.15f, 0.15f, 1.0f }; break;
    case static_cast<int>(IconCategory::ContentBrowser): col = { 0.16f, 0.16f, 0.16f, 1.0f }; break;
    case static_cast<int>(IconCategory::General): col = { 0.18f, 0.18f, 0.18f, 1.0f }; break;
    }
    for (int i = 0; i < 16 * 16; ++i) {
        placeholderData[i * 4 + 0] = static_cast<unsigned char>(col.x * 255);
        placeholderData[i * 4 + 1] = static_cast<unsigned char>(col.y * 255);
        placeholderData[i * 4 + 2] = static_cast<unsigned char>(col.z * 255);
        placeholderData[i * 4 + 3] = 255;
    }

    Texture2D tex = LoadTextureFromMem((void*)placeholderData, 16, 16, 4);
    if (tex.id != 0) {
        SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);

        IconEntry entry;
        entry.name = std::string(IconNameToString(name));
        entry.category = category;
        entry.textureId = (ImTextureID)(uintptr_t)tex.id;
        entry.size = ImVec2(16.0f, 16.0f);
        entry.loaded = true;

        m_icons[key] = std::move(entry);
        return true;
    }

    // Mark as not loaded but keep entry for graceful handling
    m_icons[key] = {};
    return false;
}

const IconEntry& IconManager::GetIcon(IconName name, IconCategory category) const {
    std::string key = std::to_string(static_cast<int>(category)) + ":" + std::to_string(static_cast<int>(name));
    auto it = m_icons.find(key);
    if (it != m_icons.end()) {
        return it->second;
    }
    // Return placeholder (static const reference issue - return by value or use get)
    // For simplicity, return the placeholder from the manager
    // In a full implementation, we'd have a static placeholder
    static IconEntry emptyEntry{};
    return emptyEntry;
}

bool IconManager::IsIconLoaded(IconName name, IconCategory category) const {
    std::string key = std::to_string(static_cast<int>(category)) + ":" + std::to_string(static_cast<int>(name));
    auto it = m_icons.find(key);
    if (it != m_icons.end() && it->second.loaded) {
        return true;
    }
    return false;
}

void IconManager::DrawIcon(IconName name, IconCategory category, ImVec2 position, ImVec2 size,
    ImU32 tint, ImGuiButtonFlags flags) {
    const IconEntry& entry = GetIcon(name, category);
    if (!entry.loaded || !entry.textureId) {
        // Draw fallback: just the category color
        ImVec4 col = ImVec4(0.5f, 0.5f, 0.5f, 1.0f);
        ImGui::GetWindowDrawList()->AddRectFilled(position.x, position.y, position.x + size.x, position.y + size.y, IM_COL32(64, 64, 64, 255));
        // Draw a question mark
        ImGui::GetWindowDrawList()->AddText(position + ImVec2(size.x * 0.1f, size.y * 0.1f), tint, "?");
        return;
    }

    ImDrawList* drawList = ImGui::GetWindowDrawList();
    drawList->AddImage(entry.textureId, ImVec2(position.x, position.y),
        ImVec2(position.x + size.x, position.y + size.size), ImVec2(0, 0), ImVec2(1, 1), tint);
}

bool IconManager::DrawIconButton(IconName name, IconCategory category, ImVec2 size,
    ImGuiButtonFlags flags) {
    // Button background
    ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyle().Colors[ImGuiCol_Button]);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImGui::GetStyle().Colors[ImGuiCol_ButtonHovered]);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImGui::GetStyle().Colors[ImGuiCol_ButtonActive]);

    bool pressed = ImGui::Button("##iconButton", size);

    // Draw the icon on top
    DrawIcon(name, category, ImVec2((ImGui::GetItemRectMin().x + ImGui::GetItemRectMax().x - size.x) * 0.5f,
        (ImGui::GetItemRectMin().y + ImGui::GetItemRectMax().y - size.y) * 0.5f), size);

    ImGui::PopStyleColor(3);

    return pressed;
}

void IconManager::DrawIconWithLabel(IconName name, IconCategory category, const char* label,
    ImVec2 iconSize, bool selected) {
    // Use a small child window or group to hold icon + label
    ImGui::PushID(static_cast<int>(name));

    // Draw icon
    ImVec2 padding(4.0f, 2.0f);
    ImVec2 iconPos = ImGui::GetCursorScreenPos();
    DrawIcon(name, category, iconPos, iconSize);

    // Label next to icon
    ImGui::SameLine();
    ImGui::Text(selected ? "%s%s" : "%s", selected ? "*" : "", label);

    ImGui::PopID();
}

bool IconManager::IconTreeNode(const char* id, ImGuiTreeNodeFlags flags, IconName icon,
    const char* label) {
    const ImVec2 start = ImGui::GetCursorScreenPos();
    const float labelOffset = ImGui::GetTreeNodeToLabelSpacing();
    const bool open = ImGui::TreeNodeEx(id, flags, "%s", "");

    const float rowHeight = ImGui::GetItemRectSize().y;
    const float iconSize = ImGui::GetFontSize() * 0.8f;
    const float iconX = start.x + labelOffset;

    // Draw icon
    DrawIcon(icon, IconCategory::Objects, ImVec2(iconX, start.y + (rowHeight - iconSize) * 0.5f), iconSize);

    ImGui::GetWindowDrawList()->AddText(ImVec2(iconX + iconSize + 6.0f, start.y + (rowHeight - ImGui::GetTextLineHeight()) * 0.5f),
        ImGui::GetColorU32(ImGuiCol_Text), label);

    return open;
}

bool IconManager::IconSmallButton(IconName name, IconCategory category) {
    const float height = ImGui::GetFontSize();
    return DrawIconButton(name, category, ImVec2(height + 10.0f, height + 2.0f));
}

std::string IconManager::IconNameToFilename(IconName name) const {
    // Map icon names to filenames (without extension)
    switch (static_cast<int>(name)) {
    case static_cast<int>(IconName::ToolbarSave): return "save";
    case static_cast<int>(IconName::ToolbarUndo): return "undo";
    case static_cast<int>(IconName::ToolbarRedo): return "redo";
    case static_cast<int>(IconName::ToolbarSelect): return "select";
    case static_cast<int>(IconName::ToolbarMove): return "move";
    case static_cast<int>(IconName::ToolbarRotate): return "rotate";
    case static_cast<int>(IconName::ToolbarScale): return "scale";
    case static_cast<int>(IconName::ToolbarPlay): return "play";
    case static_cast<int>(IconName::ToolbarPause): return "pause";
    case static_cast<int>(IconName::ToolbarStop): return "stop";
    case static_cast<int>(IconName::ToolbarAdd): return "add";
    case static_cast<int>(IconName::ToolbarDelete): return "delete";
    case static_cast<int>(IconName::ToolbarSearch): return "search";
    case static_cast<int>(IconName::ToolbarRefresh): return "refresh";
    case static_cast<int>(IconName::ToolbarSettings): return "settings";

    case static_cast<int>(IconName::ObjectCube): return "cube";
    case static_cast<int>(IconName::ObjectSphere): return "sphere";
    case static_cast<int>(IconName::ObjectPlane): return "plane";
    case static_cast<int>(IconName::ObjectCylinder): return "cylinder";
    case static_cast<int>(IconName::ObjectCone): return "cone";
    case static_cast<int>(IconName::ObjectCamera): return "camera";
    case static_cast<int>(IconName::ObjectLightDir): return "light_dir";
    case static_cast<int>(IconName::ObjectLightPoint): return "light_point";
    case static_cast<int>(IconName::ObjectLightSpot): return "light_spot";
    case static_cast<int>(IconName::ObjectEmpty): return "empty";
    case static_cast<int>(IconName::ObjectGrid): return "grid";
    case static_cast<int>(IconName::ObjectAxis): return "axis";

    case static_cast<int>(IconName::ComponentMeshRenderer): return "mesh_renderer";
    case static_cast<int>(IconName::ComponentCamera): return "camera";
    case static_cast<int>(IconName::ComponentLight): return "light";
    case static_cast<int>(IconName::ComponentRigidBody): return "rigid_body";
    case static_cast<int>(IconName::ComponentCollider): return "collider";
    case static_cast<int>(IconName::ComponentScript): return "script";
    case static_cast<int>(IconName::ComponentColliderBox): return "collider_box";
    case static_cast<int>(IconName::ComponentColliderSphere): return "collider_sphere";
    case static_cast<int>(IconName::ComponentColliderCapsule): return "collider_capsule";
    case static_cast<int>(IconName::ComponentAudioSource): return "audio_source";
    case static_cast<int>(IconName::ComponentParticleSystem): return "particle_system";
    case static_cast<int>(IconName::ComponentAnimation): return "animation";
    case static_cast<int>(IconName::ComponentTrigger): return "trigger";

    case static_cast<int>(IconName::ContentFolder): return "folder";
    case static_cast<int>(IconName::ContentFile): return "file";
    case static_cast<int>(IconName::ContentLuaScript): return "lua_script";
    case static_cast<int>(IconName::ContentTexture): return "texture";
    case static_cast<int>(IconName::ContentMaterial): return "material";
    case static_cast<int>(IconName::ContentMesh): return "mesh";
    case static_cast<int>(IconName::ContentPrefab): return "prefab";
    case static_cast<int>(IconName::ContentScene): return "scene";
    case static_cast<int>(IconName::ContentAudio): return "audio";
    case static_cast<int>(IconName::ContentFont): return "font";
    case static_cast<int>(IconName::ContentScript): return "script";
    case static_cast<int>(IconName::ContentImage): return "image";
    case static_cast<int>(IconName::ContentModel): return "model";
    case static_cast<int>(IconName::ContentAnimationClip): return "anim_clip";
    case static_cast<int>(IconName::ContentProject): return "project";
    case static_cast<int>(IconName::ContentRoot): return "root";
    case static_cast<int>(IconName::ContentSearch): return "search";
    case static_cast<int>(IconName::ContentNew): return "new";
    case static_cast<int>(IconName::ContentDelete): return "delete";

    case static_cast<int>(IconName::GeneralWarning): return "warning";
    case static_cast<int>(IconName::GeneralError): return "error";
    case static_cast<int>(IconName::GeneralSuccess): return "success";
    case static_cast<int>(IconName::GeneralInfo): return "info";
    case static_cast<int>(IconName::GeneralQuestion): return "question";
    case static_cast<int>(IconName::GeneralSearch): return "search";
    case static_cast<int>(IconName::GeneralFilter): return "filter";
    case static_cast<int>(IconName::GeneralSortAsc): return "sort_asc";
    case static_cast<int>(IconName::GeneralSortDesc): return "sort_desc";
    case static_cast<int>(IconName::GeneralRefresh): return "refresh";
    case static_cast<int>(IconName::GeneralSettings): return "settings";
    case static_cast<int>(IconName::GeneralAbout): return "about";
    case static_cast<int>(IconName::GeneralHelp): return "help";
    case static_cast<int>(IconName::GeneralClose): return "close";
    case static_cast<int>(IconName::GeneralMinimize): return "minimize";
    case static_cast<int>(IconName::GeneralMaximize): return "maximize";
    case static_cast<int>(IconName::GeneralRestore): return "restore";
    case static_cast<int>(IconName::GeneralDisconnect): return "disconnect";
    default: return "unknown";
    }
}

std::string IconManager::IconNameToString(IconName name) const {
    switch (static_cast<int>(name)) {
    case static_cast<int>(IconName::ToolbarSave): return "ToolbarSave";
    case static_cast<int>(IconName::ToolbarUndo): return "ToolbarUndo";
    case static_cast<int>(IconName::ToolbarRedo): return "ToolbarRedo";
    case static_cast<int>(IconName::ToolbarSelect): return "ToolbarSelect";
    case static_cast<int>(IconName::ToolbarMove): return "ToolbarMove";
    case static_cast<int>(IconName::ToolbarRotate): return "ToolbarRotate";
    case static_cast<int>(IconName::ToolbarScale): return "ToolbarScale";
    case static_cast<int>(IconName::ToolbarPlay): return "ToolbarPlay";
    case static_cast<int>(IconName::ToolbarPause): return "ToolbarPause";
    case static_cast<int>(IconName::ToolbarStop): return "ToolbarStop";
    case static_cast<int>(IconName::ToolbarAdd): return "ToolbarAdd";
    case static_cast<int>(IconName::ToolbarDelete): return "ToolbarDelete";
    case static_cast<int>(IconName::ToolbarSearch): return "ToolbarSearch";
    case static_cast<int>(IconName::ToolbarRefresh): return "ToolbarRefresh";
    case static_cast<int>(IconName::ToolbarSettings): return "ToolbarSettings";

    case static_cast<int>(IconName::ObjectCube): return "ObjectCube";
    case static_cast<int>(IconName::ObjectSphere): return "ObjectSphere";
    case static_cast<int>(IconName::ObjectPlane): return "ObjectPlane";
    case static_cast<int>(IconName::ObjectCylinder): return "ObjectCylinder";
    case static_cast<int>(IconName::ObjectCone): return "ObjectCone";
    case static_cast<int>(IconName::ObjectCamera): return "ObjectCamera";
    case static_cast<int>(IconName::ObjectLightDir): return "ObjectLightDir";
    case static_cast<int>(IconName::ObjectLightPoint): return "ObjectLightPoint";
    case static_cast<int>(IconName::ObjectLightSpot): return "ObjectLightSpot";
    case static_cast<int>(IconName::ObjectEmpty): return "ObjectEmpty";
    case static_cast<int>(IconName::ObjectGrid): return "ObjectGrid";
    case static_cast<int>(IconName::ObjectAxis): return "ObjectAxis";

    case static_cast<int>(IconName::ComponentMeshRenderer): return "ComponentMeshRenderer";
    case static_cast<int>(IconName::ComponentCamera): return "ComponentCamera";
    case static_cast<int>(IconName::ComponentLight): return "ComponentLight";
    case static_cast<int>(IconName::ComponentRigidBody): return "ComponentRigidBody";
    case static_cast<int>(IconName::ComponentCollider): return "ComponentCollider";
    case static_cast<int>(IconName::ComponentScript): return "ComponentScript";
    case static_cast<int>(IconName::ComponentColliderBox): return "ComponentColliderBox";
    case static_cast<int>(IconName::ComponentColliderSphere): return "ComponentColliderSphere";
    case static_cast<int>(IconName::ComponentColliderCapsule): return "ComponentColliderCapsule";
    case static_cast<int>(IconName::ComponentAudioSource): return "ComponentAudioSource";
    case static_cast<int>(IconName::ComponentParticleSystem): return "ComponentParticleSystem";
    case static_cast<int>(IconName::ComponentAnimation): return "ComponentAnimation";
    case static_cast<int>(IconName::ComponentTrigger): return "ComponentTrigger";

    case static_cast<int>(IconName::ContentFolder): return "ContentFolder";
    case static_cast<int>(IconName::ContentFile): return "ContentFile";
    case static_cast<int>(IconName::ContentLuaScript): return "ContentLuaScript";
    case static_cast<int>(IconName::ContentTexture): return "ContentTexture";
    case static_cast<int>(IconName::ContentMaterial): return "ContentMaterial";
    case static_cast<int>(IconName::ContentMesh): return "ContentMesh";
    case static_cast<int>(IconName::ContentPrefab): return "ContentPrefab";
    case static_cast<int>(IconName::ContentScene): return "ContentScene";
    case static_cast<int>(IconName::ContentAudio): return "ContentAudio";
    case static_cast<int>(IconName::ContentFont): return "ContentFont";
    case static_cast<int>(IconName::ContentScript): return "ContentScript";
    case static_cast<int>(IconName::ContentImage): return "ContentImage";
    case static_cast<int>(IconName::ContentModel): return "ContentModel";
    case static_cast<int>(IconName::ContentAnimationClip): return "ContentAnimationClip";
    case static_cast<int>(IconName::ContentProject): return "ContentProject";
    case static_cast<int>(IconName::ContentRoot): return "ContentRoot";
    case static_cast<int>(IconName::ContentSearch): return "ContentSearch";
    case static_cast<int>(IconName::ContentNew): return "ContentNew";
    case static_cast<int>(IconName::ContentDelete): return "ContentDelete";

    case static_cast<int>(IconName::GeneralWarning): return "GeneralWarning";
    case static_cast<int>(IconName::GeneralError): return "GeneralError";
    case static_cast<int>(IconName::GeneralSuccess): return "GeneralSuccess";
    case static_cast<int>(IconName::GeneralInfo): return "GeneralInfo";
    case static_cast<int>(IconName::GeneralQuestion): return "GeneralQuestion";
    case static_cast<int>(IconName::GeneralSearch): return "GeneralSearch";
    case static_cast<int>(IconName::GeneralFilter): return "GeneralFilter";
    case static_cast<int>(IconName::GeneralSortAsc): return "GeneralSortAsc";
    case static_cast<int>(IconName::GeneralSortDesc): return "GeneralSortDesc";
    case static_cast<int>(IconName::GeneralRefresh): return "GeneralRefresh";
    case static_cast<int>(IconName::GeneralSettings): return "GeneralSettings";
    case static_cast<int>(IconName::GeneralAbout): return "GeneralAbout";
    case static_cast<int>(IconName::GeneralHelp): return "GeneralHelp";
    case static_cast<int>(IconName::GeneralClose): return "GeneralClose";
    case static_cast<int>(IconName::GeneralMinimize): return "GeneralMinimize";
    case static_cast<int>(IconName::GeneralMaximize): return "GeneralMaximize";
    case static_cast<int>(IconName::GeneralRestore): return "GeneralRestore";
    case static_cast<int>(IconName::GeneralDisconnect): return "GeneralDisconnect";
    default: return "Unknown";
    }
}

std::string IconManager::GetIconPath(IconName name, IconCategory category) const {
    return m_basePath + "/" + IconCategoryToDir(category) + "/" + IconNameToFilename(name) + ".png";
}

std::vector<IconName> IconManager::GetIconNames(IconCategory category) const {
    std::vector<IconName> names;
    // Return all icon names - in a full implementation, we'd filter by those actually loaded
    for (int i = 0; i < static_cast<int>(IconName::Count); ++i) {
        // This is a simplification - we'd need to define a range per category
        names.push static_cast<IconName>(i);
    }
    return names;
}

std::string IconManager::IconCategoryToDir(IconCategory category) const {
    switch (static_cast<int>(category)) {
    case static_cast<int>(IconCategory::Toolbar): return "Toolbar";
    case static_cast<int>(IconCategory::Objects): return "Objects";
    case static_cast<int>(IconCategory::Components): return "Components";
    case static_cast<int>(IconCategory::ContentBrowser): return "ContentBrowser";
    case static_cast<int>(IconCategory::General): return "General";
    default: return "General";
    }
}
