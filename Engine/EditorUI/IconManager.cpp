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
    // Build lookup key from category and name
    std::string key = std::to_string(static_cast<int>(category)) + ":" + std::to_string(static_cast<int>(name));

    // Return early if already loaded
    if (m_icons.find(key) != m_icons.end() && m_icons[key].loaded) {
        return true;
    }

    // Try to load from file
    std::string filename = IconNameToFilename(name);
    std::string filepath = m_basePath + "/" + IconCategoryToDir(category) + "/" + filename + ".png";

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

    // Last resort: keep placeholder as unloaded
    m_icons[key] = { std::string(IconNameToString(name)), category, nullptr, ImVec2(0.0f, 0.0f), false };
    return false;
}

const IconEntry& IconManager::GetIcon(IconName name, IconCategory category) const {
    std::string key = std::to_string(static_cast<int>(category)) + ":" + std::to_string(static_cast<int>(name));
    auto it = m_icons.find(key);
    if (it != m_icons.end()) {
        return it->second;
    }
    // Return static reference to placeholder (note: this is const, so we need a static)
    static IconEntry emptyEntry{ "", IconCategory::General, nullptr, ImVec2(0.0f, 0.0f), false };
    return emptyEntry;
}

bool IconManager::IsIconLoaded(IconName name, IconCategory category) const {
    std::string key = std::to_string(static_cast<int>(category)) + ":" + std::to_string(static_cast<int>(name));
    auto it = m_icons.find(key);
    if (it != m_icons.end()) {
        return it->second.loaded;
    }
    return false;
}

void IconManager::DrawIcon(IconName name, IconCategory category, ImVec2 position, ImVec2 size,
    ImU32 tint, ImGuiButtonFlags flags) {
    if (IsIconLoaded(name, category)) {
        const IconEntry& entry = GetIcon(name, category);
        ImDrawList* drawList = ImGui::GetWindowDrawList();
        drawList->AddImage(entry.textureId, position, ImVec2(position.x + size.x, position.y + size.y),
            ImVec2(0, 0), ImVec2(1, 1), tint);
    } else {
        // Fallback: draw a colored rectangle
        ImGui::GetWindowDrawList()->AddRectFilled(position, ImVec2(position.x + size.x, position.y + size.y),
            tint ? tint : IM_COL32_GRAY);
    }
}

bool IconManager::DrawIconButton(IconName name, IconCategory category, ImVec2 size,
    ImGuiButtonFlags flags) {
    ImGui::PushID(static_cast<int>(name));
    ImU32 tint = IM_COL32_WHITE;
    bool clicked = ImGui::ImageButton("", GetIcon(name, category).textureId, size, ImVec2(0, 0), ImVec2(1, 1), tint, flags);
    ImGui::PopID();
    return clicked;
}

void IconManager::DrawIconWithLabel(IconName name, IconCategory category, const char* label,
    ImVec2 iconSize, bool selected) {
    ImGui::PushID(static_cast<int>(name));
    if (ImGui::TreeNodeEx(label, 0, "%s", label)) {
        DrawIcon(name, category, ImVec2(ImGui::GetCursorPosX(), ImGui::GetCursorPosY()), iconSize);
        ImGui::TreePop();
    }
    ImGui::PopID();
}

bool IconManager::IconTreeNode(const char* id, ImGuiTreeNodeFlags flags, IconName icon,
    const char* label) {
    // Standard ImGui tree node with icon
    ImGui::PushID(static_cast<int>(icon));
    bool open = ImGui::TreeNodeEx(id, flags, "%s", label ? label : "");
    ImGui::PopID();

    if (open) {
        // Draw icon inside the tree node
        if (IsIconLoaded(icon, IconCategory::Toolbar)) {
            const IconEntry& entry = GetIcon(icon, IconCategory::Toolbar);
            ImGui::SameLine();
            ImGui::Image(entry.textureId, ImVec2(ImGui::GetFontSize(), ImGui::GetFontSize()),
                ImVec2(0, 0), ImVec2(1, 1));
        }
    }
    return open;
}

bool IconManager::IconSmallButton(IconName name, IconCategory category) {
    return DrawIconButton(name, category, ImVec2(ImGui::GetFontSize(), ImGui::GetFontSize()));
}

std::string IconManager::GetIconPath(IconName name, IconCategory category) const {
    (void)category; // unused for path generation
    return IconNameToFilename(name) + ".png";
}

std::vector<IconName> IconManager::GetIconNames(IconCategory category) const {
    std::vector<IconName> names;
    // Return all icon names for the given category
    for (int i = 0; i < static_cast<int>(IconName::Count); ++i) {
        // Filter by category would require knowing which icons belong to which category
        // For now, return all names
        names.push_back(static_cast<IconName>(i));
    }
    return names;
}

std::string IconManager::IconNameToFilename(IconName name) const {
    // Convert IconName enum to filename string
    // This is a simplification - a full implementation would use a switch or map
    // Map the icon name to a reasonable filename
    int idx = static_cast<int>(name);
    if (idx >= 0 && idx < 15) { // Toolbar icons
        // Use a generic mapping based on the name
        switch (idx) {
        case 0: return "ToolbarSave";
        case 1: return "ToolbarUndo";
        case 2: return "ToolbarRedo";
        case 3: return "ToolbarSelect";
        case 4: return "ToolbarMove";
        case 5: return "ToolbarRotate";
        case 6: return "ToolbarScale";
        case 7: return "ToolbarPlay";
        case 8: return "ToolbarPause";
        case 9: return "ToolbarStop";
        case 10: return "ToolbarAdd";
        case 11: return "ToolbarDelete";
        case 12: return "ToolbarSearch";
        case 13: return "ToolbarRefresh";
        case 14: return "ToolbarSettings";
        default: return "unknown";
        }
    } else if (idx >= 15 && idx < 27) { // Object icons
        idx -= 15;
        switch (idx) {
        case 0: return "ObjectCube";
        case 1: return "ObjectSphere";
        case 2: return "ObjectPlane";
        case 3: return "ObjectCylinder";
        case 4: return "ObjectCone";
        case 5: return "ObjectCamera";
        case 6: return "ObjectLightDir";
        case 7: return "ObjectLightPoint";
        case 8: return "ObjectLightSpot";
        case 9: return "ObjectEmpty";
        case 10: return "ObjectGrid";
        case 11: return "ObjectAxis";
        default: return "unknown";
        }
    } else if (idx >= 27 && idx < 41) { // Component icons
        idx -= 27;
        switch (idx) {
        case 0: return "ComponentMeshRenderer";
        case 1: return "ComponentCamera";
        case 2: return "ComponentLight";
        case 3: return "ComponentRigidBody";
        case 4: return "ComponentCollider";
        case 5: return "ComponentScript";
        case 6: return "ComponentColliderBox";
        case 7: return "ComponentColliderSphere";
        case 8: return "ComponentColliderCapsule";
        case 9: return "ComponentAudioSource";
        case 10: return "ComponentParticleSystem";
        case 11: return "ComponentAnimation";
        case 12: return "ComponentTrigger";
        default: return "unknown";
        }
    } else if (idx >= 41 && idx < 61) { // Content Browser icons
        idx -= 41;
        switch (idx) {
        case 0: return "ContentFolder";
        case 1: return "ContentFile";
        case 2: return "ContentLuaScript";
        case 3: return "ContentTexture";
        case 4: return "ContentMaterial";
        case 5: return "ContentMesh";
        case 6: return "ContentPrefab";
        case 7: return "ContentScene";
        case 8: return "ContentAudio";
        case 9: return "ContentFont";
        case 10: return "ContentScript";
        case 11: return "ContentImage";
        case 12: return "ContentModel";
        case 13: return "ContentAnimationClip";
        case 14: return "ContentProject";
        case 15: return "ContentRoot";
        case 16: return "ContentSearch";
        case 17: return "ContentNew";
        case 18: return "ContentDelete";
        default: return "unknown";
        }
    } else { // General icons
        idx -= 61;
        switch (idx) {
        case 0: return "GeneralWarning";
        case 1: return "GeneralError";
        case 2: return "GeneralSuccess";
        case 3: return "GeneralInfo";
        case 4: return "GeneralQuestion";
        case 5: return "GeneralSearch";
        case 6: return "GeneralFilter";
        case 7: return "GeneralSortAsc";
        case 8: return "GeneralSortDesc";
        case 9: return "GeneralRefresh";
        case 10: return "GeneralSettings";
        case 11: return "GeneralAbout";
        case 12: return "GeneralHelp";
        case 13: return "GeneralClose";
        case 14: return "GeneralMinimize";
        case 15: return "GeneralMaximize";
        case 16: return "GeneralRestore";
        case 17: return "GeneralDisconnect";
        default: return "unknown";
        }
    }
}

std::string IconManager::IconNameToString(IconName name) const {
    // Convert IconName enum to string
    int idx = static_cast<int>(name);
    if (idx >= 0 && idx < 15) {
        switch (idx) {
        case 0: return "ToolbarSave";
        case 1: return "ToolbarUndo";
        case 2: return "ToolbarRedo";
        case 3: return "ToolbarSelect";
        case 4: return "ToolbarMove";
        case 5: return "ToolbarRotate";
        case 6: return "ToolbarScale";
        case 7: return "ToolbarPlay";
        case 8: return "ToolbarPause";
        case 9: return "ToolbarStop";
        case 10: return "ToolbarAdd";
        case 11: return "ToolbarDelete";
        case 12: return "ToolbarSearch";
        case 13: return "ToolbarRefresh";
        case 14: return "ToolbarSettings";
        default: return "unknown";
        }
    } else if (idx >= 15 && idx < 27) {
        idx -= 15;
        switch (idx) {
        case 0: return "ObjectCube";
        case 1: return "ObjectSphere";
        case 2: return "ObjectPlane";
        case 3: return "ObjectCylinder";
        case 4: return "ObjectCone";
        case 5: return "ObjectCamera";
        case 6: return "ObjectLightDir";
        case 7: return "ObjectLightPoint";
        case 8: return "ObjectLightSpot";
        case 9: return "ObjectEmpty";
        case 10: return "ObjectGrid";
        case 11: return "ObjectAxis";
        default: return "unknown";
        }
    } else if (idx >= 27 && idx < 41) {
        idx -= 27;
        switch (idx) {
        case 0: return "ComponentMeshRenderer";
        case 1: return "ComponentCamera";
        case 2: return "ComponentLight";
        case 3: return "ComponentRigidBody";
        case 4: return "ComponentCollider";
        case 5: return "ComponentScript";
        case 6: return "ComponentColliderBox";
        case 7: return "ComponentColliderSphere";
        case 8: return "ComponentColliderCapsule";
        case 9: return "ComponentAudioSource";
        case 10: return "ComponentParticleSystem";
        case 11: return "ComponentAnimation";
        case 12: return "ComponentTrigger";
        default: return "unknown";
        }
    } else if (idx >= 41 && idx < 61) {
        idx -= 41;
        switch (idx) {
        case 0: return "ContentFolder";
        case 1: return "ContentFile";
        case 2: return "ContentLuaScript";
        case 3: return "ContentTexture";
        case 4: return "ContentMaterial";
        case 5: return "ContentMesh";
        case 6: return "ContentPrefab";
        case 7: return "ContentScene";
        case 8: return "ContentAudio";
        case 9: return "ContentFont";
        case 10: return "ContentScript";
        case 11: return "ContentImage";
        case 12: return "ContentModel";
        case 13: return "ContentAnimationClip";
        case 14: return "ContentProject";
        case 15: return "ContentRoot";
        case 16: return "ContentSearch";
        case 17: return "ContentNew";
        case 18: return "ContentDelete";
        default: return "unknown";
        }
    } else {
        idx -= 61;
        switch (idx) {
        case 0: return "GeneralWarning";
        case 1: return "GeneralError";
        case 2: return "GeneralSuccess";
        case 3: return "GeneralInfo";
        case 4: return "GeneralQuestion";
        case 5: return "GeneralSearch";
        case 6: return "GeneralFilter";
        case 7: return "GeneralSortAsc";
        case 8: return "GeneralSortDesc";
        case 9: return "GeneralRefresh";
        case 10: return "GeneralSettings";
        case 11: return "GeneralAbout";
        case 12: return "GeneralHelp";
        case 13: return "GeneralClose";
        case 14: return "GeneralMinimize";
        case 15: return "GeneralMaximize";
        case 16: return "GeneralRestore";
        case 17: return "GeneralDisconnect";
        default: return "unknown";
        }
    }
}

} // namespace Engine::EditorUI