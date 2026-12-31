#include "Engine/EditorUI/IconManager.h"

#include "imgui.h"

#include <raylib.h>
#include <filesystem>
#include <algorithm>
#include <iostream>
#include <cassert>

namespace Engine::EditorUI {

// ---------------------------------------------------------------------
// IconRegistry implementation
// ---------------------------------------------------------------------

IconRegistry IconRegistry::s_instance;

bool IconRegistry::registerIcon(IconName name, const IconMetadata& metadata) {
    // Check for duplicate registration
    if (m_registry.find(name) != m_registry.end()) {
        // Duplicate — do not overwrite; keep existing entry
        return false;
    }
    m_registry[name] = metadata;
    return true;
}

const IconMetadata& IconRegistry::operator[](IconName name) const {
    auto it = m_registry.find(name);
    if (it != m_registry.end()) {
        return it->second;
    }
    return m_nullEntry;
}

const IconMetadata* IconRegistry::find(IconName name) const {
    auto it = m_registry.find(name);
    if (it != m_registry.end()) {
        return &it->second;
    }
    return nullptr;
}

std::vector<IconMetadata> IconRegistry::getCategoryIcons(IconCategory category) const {
    std::vector<IconMetadata> result;
    for (const auto& pair : m_registry) {
        if (pair.second.category == category) {
            result.push_back(pair.second);
        }
    }
    return result;
}

std::vector<IconName> IconRegistry::getAllNames() const {
    std::vector<IconName> names;
    names.reserve(m_registry.size());
    for (const auto& pair : m_registry) {
        names.push_back(pair.first);
    }
    return names;
}

bool IconRegistry::isRegistered(IconName name) const {
    return m_registry.find(name) != m_registry.end();
}

ImVec2 IconRegistry::getDefaultSize(IconName name) const {
    auto it = m_registry.find(name);
    if (it != m_registry.end()) {
        return it->second.defaultSize;
    }
    return { 16.0f, 16.0f };
}

std::string IconRegistry::getAssetFilename(IconName name) const {
    auto it = m_registry.find(name);
    if (it != m_registry.end()) {
        return it->second.assetFilename;
    }
    return "";
}

std::string IconRegistry::getDisplayName(IconName name) const {
    auto it = m_registry.find(name);
    if (it != m_registry.end()) {
        return it->second.displayName;
    }
    // Fallback: generate from the enum name
    return std::string(IconNameToString(name));
}

std::string IconRegistry::getTooltip(IconName name) const {
    auto it = m_registry.find(name);
    if (it != m_registry.end()) {
        return it->second.tooltip;
    }
    return "";
}

bool IconRegistry::isTintable(IconName name) const {
    auto it = m_registry.find(name);
    if (it != m_registry.end()) {
        return it->second.tintable;
    }
    return false;
}

bool IconRegistry::isThemeAware(IconName name) const {
    auto it = m_registry.find(name);
    if (it != m_registry.end()) {
        return it->second.themeAware;
    }
    return false;
}

std::string IconRegistry::getLightVariant(IconName name) const {
    auto it = m_registry.find(name);
    if (it != m_registry.end()) {
        return it->second.lightVariant;
    }
    return "";
}

std::string IconRegistry::getDarkVariant(IconName name) const {
    auto it = m_registry.find(name);
    if (it != m_registry.end()) {
        return it->second.darkVariant;
    }
    return "";
}

IconCategory IconRegistry::getCategory(IconName name) const {
    auto it = m_registry.find(name);
    if (it != m_registry.end()) {
        return it->second.category;
    }
    return IconCategory::General;
}

std::vector<IconMetadata> IconRegistry::getTintableIcons() const {
    std::vector<IconMetadata> result;
    for (const auto& pair : m_registry) {
        if (pair.second.tintable) {
            result.push_back(pair.second);
        }
    }
    return result;
}

std::vector<IconMetadata> IconRegistry::getThemeAwareIcons() const {
    std::vector<IconMetadata> result;
    for (const auto& pair : m_registry) {
        if (pair.second.themeAware) {
            result.push_back(pair.second);
        }
    }
    return result;
}

const IconMetadata& IconRegistry::nullEntry() {
    return s_instance.m_nullEntry;
}

IconRegistry& IconRegistry::getRegistry() {
    return s_instance;
}

// ---------------------------------------------------------------------
// Static mapping helpers (legacy — kept for backward compatibility)
// ---------------------------------------------------------------------

Engine::EditorUI::IconName OldIconToNew(Engine::EditorUI::Icon icon) {
    // Map old Icon enum to new IconName semantic identifiers
    switch (icon) {
    case Engine::EditorUI::Icon::ToolbarSave: return Engine::EditorUI::IconName::ToolbarSave;
    case Engine::EditorUI::Icon::ToolbarUndo: return Engine::EditorUI::IconName::ToolbarUndo;
    case Engine::EditorUI::Icon::ToolbarRedo: return Engine::EditorUI::IconName::ToolbarRedo;
    case Engine::EditorUI::Icon::ToolbarSelect: return Engine::EditorUI::IconName::ToolbarSelect;
    case Engine::EditorUI::Icon::ToolbarMove: return Engine::EditorUI::IconName::ToolbarMove;
    case Engine::EditorUI::Icon::ToolbarRotate: return Engine::EditorUI::IconName::ToolbarRotate;
    case Engine::EditorUI::Icon::ToolbarScale: return Engine::EditorUI::IconName::ToolbarScale;
    case Engine::EditorUI::Icon::ToolbarPlay: return Engine::EditorUI::IconName::ToolbarPlay;
    case Engine::EditorUI::Icon::ToolbarPause: return Engine::EditorUI::IconName::ToolbarPause;
    case Engine::EditorUI::Icon::ToolbarStop: return Engine::EditorUI::IconName::ToolbarStop;
    case Engine::EditorUI::Icon::ToolbarAdd: return Engine::EditorUI::IconName::ToolbarAdd;
    case Engine::EditorUI::Icon::ToolbarDelete: return Engine::EditorUI::IconName::ToolbarDelete;
    case Engine::EditorUI::Icon::ToolbarSearch: return Engine::EditorUI::IconName::ToolbarSearch;
    case Engine::EditorUI::Icon::ToolbarRefresh: return Engine::EditorUI::IconName::ToolbarRefresh;
    case Engine::EditorUI::Icon::ToolbarSettings: return Engine::EditorUI::IconName::ToolbarSettings;
    case Engine::EditorUI::Icon::ObjectCube: return Engine::EditorUI::IconName::ObjectCube;
    case Engine::EditorUI::Icon::ObjectSphere: return Engine::EditorUI::IconName::ObjectSphere;
    case Engine::EditorUI::Icon::ObjectPlane: return Engine::EditorUI::IconName::ObjectPlane;
    case Engine::EditorUI::Icon::ObjectCylinder: return Engine::EditorUI::IconName::ObjectCylinder;
    case Engine::EditorUI::Icon::ObjectCone: return Engine::EditorUI::IconName::ObjectCone;
    case Engine::EditorUI::Icon::ObjectCamera: return Engine::EditorUI::IconName::ObjectCamera;
    case Engine::EditorUI::Icon::ObjectLightDir: return Engine::EditorUI::IconName::ObjectLightDir;
    case Engine::EditorUI::Icon::ObjectLightPoint: return Engine::EditorUI::IconName::ObjectLightPoint;
    case Engine::EditorUI::Icon::ObjectLightSpot: return Engine::EditorUI::IconName::ObjectLightSpot;
    case Engine::EditorUI::Icon::ObjectEmpty: return Engine::EditorUI::IconName::ObjectEmpty;
    case Engine::EditorUI::Icon::ObjectGrid: return Engine::EditorUI::IconName::ObjectGrid;
    case Engine::EditorUI::Icon::ObjectAxis: return Engine::EditorUI::IconName::ObjectAxis;
    case Engine::EditorUI::Icon::ComponentMeshRenderer: return Engine::EditorUI::IconName::ComponentMeshRenderer;
    case Engine::EditorUI::Icon::ComponentCamera: return Engine::EditorUI::IconName::ComponentCamera;
    case Engine::EditorUI::Icon::ComponentLight: return Engine::EditorUI::IconName::ComponentLight;
    case Engine::EditorUI::Icon::ComponentRigidBody: return Engine::EditorUI::IconName::ComponentRigidBody;
    case Engine::EditorUI::Icon::ComponentCollider: return Engine::EditorUI::IconName::ComponentCollider;
    case Engine::EditorUI::Icon::ComponentScript: return Engine::EditorUI::IconName::ComponentScript;
    case Engine::EditorUI::Icon::ComponentColliderBox: return Engine::EditorUI::IconName::ComponentColliderBox;
    case Engine::EditorUI::Icon::ComponentColliderSphere: return Engine::EditorUI::IconName::ComponentColliderSphere;
    case Engine::EditorUI::Icon::ComponentColliderCapsule: return Engine::EditorUI::IconName::ComponentColliderCapsule;
    case Engine::EditorUI::Icon::ComponentAudioSource: return Engine::EditorUI::IconName::ComponentAudioSource;
    case Engine::EditorUI::Icon::ComponentParticleSystem: return Engine::EditorUI::IconName::ComponentParticleSystem;
    case Engine::EditorUI::Icon::ComponentAnimation: return Engine::EditorUI::IconName::ComponentAnimation;
    case Engine::EditorUI::Icon::ComponentTrigger: return Engine::EditorUI::IconName::ComponentTrigger;
    case Engine::EditorUI::Icon::ContentFolder: return Engine::EditorUI::IconName::ContentFolder;
    case Engine::EditorUI::Icon::ContentFile: return Engine::EditorUI::IconName::ContentFile;
    case Engine::EditorUI::Icon::ContentLuaScript: return Engine::EditorUI::IconName::ContentLuaScript;
    case Engine::EditorUI::Icon::ContentTexture: return Engine::EditorUI::IconName::ContentTexture;
    case Engine::EditorUI::Icon::ContentMaterial: return Engine::EditorUI::IconName::ContentMaterial;
    case Engine::EditorUI::Icon::ContentMesh: return Engine::EditorUI::IconName::ContentMesh;
    case Engine::EditorUI::Icon::ContentPrefab: return Engine::EditorUI::IconName::ContentPrefab;
    case Engine::EditorUI::Icon::ContentScene: return Engine::EditorUI::IconName::ContentScene;
    case Engine::EditorUI::Icon::ContentAudio: return Engine::EditorUI::IconName::ContentAudio;
    case Engine::EditorUI::Icon::ContentFont: return Engine::EditorUI::IconName::ContentFont;
    case Engine::EditorUI::Icon::ContentScript: return Engine::EditorUI::IconName::ContentScript;
    case Engine::EditorUI::Icon::ContentImage: return Engine::EditorUI::IconName::ContentImage;
    case Engine::EditorUI::Icon::ContentModel: return Engine::EditorUI::IconName::ContentModel;
    case Engine::EditorUI::Icon::ContentAnimationClip: return Engine::EditorUI::IconName::ContentAnimationClip;
    case Engine::EditorUI::Icon::ContentProject: return Engine::EditorUI::IconName::ContentProject;
    case Engine::EditorUI::Icon::ContentRoot: return Engine::EditorUI::IconName::ContentRoot;
    case Engine::EditorUI::Icon::ContentSearch: return Engine::EditorUI::IconName::ContentSearch;
    case Engine::EditorUI::Icon::ContentNew: return Engine::EditorUI::IconName::ContentNew;
    case Engine::EditorUI::Icon::ContentDelete: return Engine::EditorUI::IconName::ContentDelete;
    case Engine::EditorUI::Icon::GeneralWarning: return Engine::EditorUI::IconName::GeneralWarning;
    case Engine::EditorUI::Icon::GeneralError: return Engine::EditorUI::IconName::GeneralError;
    case Engine::EditorUI::Icon::GeneralSuccess: return Engine::EditorUI::IconName::GeneralSuccess;
    case Engine::EditorUI::Icon::GeneralInfo: return Engine::EditorUI::IconName::GeneralInfo;
    case Engine::EditorUI::Icon::GeneralQuestion: return Engine::EditorUI::IconName::GeneralQuestion;
    case Engine::EditorUI::Icon::GeneralSearch: return Engine::EditorUI::IconName::GeneralSearch;
    case Engine::EditorUI::Icon::GeneralFilter: return Engine::EditorUI::IconName::GeneralFilter;
    case Engine::EditorUI::Icon::GeneralSortAsc: return Engine::EditorUI::IconName::GeneralSortAsc;
    case Engine::EditorUI::Icon::GeneralSortDesc: return Engine::EditorUI::IconName::GeneralSortDesc;
    case Engine::EditorUI::Icon::GeneralRefresh: return Engine::EditorUI::IconName::GeneralRefresh;
    case Engine::EditorUI::Icon::GeneralSettings: return Engine::EditorUI::IconName::GeneralSettings;
    case Engine::EditorUI::Icon::GeneralAbout: return Engine::EditorUI::IconName::GeneralAbout;
    case Engine::EditorUI::Icon::GeneralHelp: return Engine::EditorUI::IconName::GeneralHelp;
    case Engine::EditorUI::Icon::GeneralClose: return Engine::EditorUI::IconName::GeneralClose;
    case Engine::EditorUI::Icon::GeneralMinimize: return Engine::EditorUI::IconName::GeneralMinimize;
    case Engine::EditorUI::Icon::GeneralMaximize: return Engine::EditorUI::IconName::GeneralMaximize;
    case Engine::EditorUI::Icon::GeneralRestore: return Engine::EditorUI::IconName::GeneralRestore;
    case Engine::EditorUI::Icon::GeneralDisconnect: return Engine::EditorUI::IconName::GeneralDisconnect;
    default: return Engine::EditorUI::IconName::ToolbarSave; // fallback
    }
}

// Deprecated: Use IconRegistry::getAssetFilename() instead.
std::string GetIconFilename(Engine::EditorUI::IconName name, Engine::EditorUI::IconCategory category) {
    // Fallback: construct filename from enum position (legacy behavior)
    // New code should use IconRegistry::getAssetFilename(name)
    std::string basename = IconNameToString(name);
    return basename + ".png";
}

// Deprecated: Use IconRegistry instead.
std::string GetIconPath(Engine::EditorUI::IconName name, Engine::EditorUI::IconCategory category) {
    // Fallback: construct path from enum position (legacy behavior)
    // New code should use IconRegistry and the loader
    std::string basename = IconNameToString(name);
    return "Assets/Editor/Icons/" + std::string(IconCategoryToDir(category)) + "/" + basename + ".png";
}

// Icon name string conversion (deprecated in favor of registry lookup)
std::string IconNameToString(Engine::EditorUI::IconName name) {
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
        case 13: return "unknown"; // extra icon not in original enum range but present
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

// Category to directory name (deprecated in favor of registry)
std::string IconCategoryToDir(Engine::EditorUI::IconCategory category) {
    switch (category) {
    case IconCategory::Toolbar: return "Toolbar";
    case IconCategory::Objects: return "Objects";
    case IconCategory::Components: return "Components";
    case IconCategory::ContentBrowser: return "ContentBrowser";
    case IconCategory::General: return "General";
    default: return "General";
    }
}

// ---------------------------------------------------------------------
// IconManager implementation — now uses IconRegistry
// ---------------------------------------------------------------------

IconManager::IconManager()
    : m_basePath("Assets/Editor/Icons") {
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
    // The IconRegistry is already populated at this point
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
    // First check the registry for metadata
    const IconMetadata* meta = IconRegistry::getRegistry().find(name);
    if (!meta) {
        // Icon not in registry — try legacy path construction
        std::string filepath = GetIconPath(name, category);
        return loadFromPath(filepath);
    }

    // Build lookup key from icon name only (category is part of the registry entry)
    std::string key = std::string(IconNameToString(name));

    // Return early if already loaded
    auto it = m_icons.find(key);
    if (it != m_icons.end() && it->second.loaded) {
        return true;
    }

    // Try to load from the path specified in registry metadata
    std::string filename = meta->assetFilename;
    if (filename.empty()) {
        // Fallback: construct from name
        filename = IconNameToString(name);
    }
    std::string filepath = m_basePath + "/" + IconCategoryToDir(category) + "/" + filename + ".png";

    if (std::filesystem::exists(filepath)) {
        Texture2D tex = LoadTexture(filepath.c_str());
        if (tex.id != 0) {
            SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);

            IconEntry entry;
            entry.name = meta->displayName;
            entry.category = meta->category;
            entry.textureId = (ImTextureID)(uintptr_t)tex.id;
            entry.size = ImVec2(static_cast<float>(tex.width), static_cast<float>(tex.height));
            entry.loaded = true;

            // If this is a new entry, add it; if updating, replace
            auto [pairIt, inserted] = m_icons.try_emplace(key, std::move(entry));
            if (!inserted) {
                // Already exists, update it
                pairIt->second = std::move(entry);
            }
            return true;
        }
    }

    // Fallback: create a minimal placeholder texture
    // Color by category
    ImVec4 col = ImVec4(0.5f, 0.5f, 0.5f, 1.0f); // gray placeholder
    switch (static_cast<int>(category)) {
    case static_cast<int>(IconCategory::Toolbar): col = { 0.12f, 0.12f, 0.12f, 1.0f }; break;
    case static_cast<int>(IconCategory::Objects): col = { 0.14f, 0.14f, 0.14f, 1.0f }; break;
    case static_cast<int>(IconCategory::Components): col = { 0.15f, 0.15f, 0.15f, 1.0f }; break;
    case static_cast<int>(IconCategory::ContentBrowser): col = { 0.16f, 0.16f, 0.16f, 1.0f }; break;
    case static_cast<int>(IconCategory::General): col = { 0.18f, 0.18f, 0.18f, 1.0f }; break;
    }
    Color placeholderColor{
        static_cast<unsigned char>(col.x * 255.0f),
        static_cast<unsigned char>(col.y * 255.0f),
        static_cast<unsigned char>(col.z * 255.0f),
        255
    };
    Image placeholderImage = GenImageColor(16, 16, placeholderColor);
    Texture2D tex = LoadTextureFromImage(placeholderImage);
    UnloadImage(placeholderImage);
    if (tex.id != 0) {
        SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);

        IconEntry entry;
        entry.name = meta->displayName;
        entry.category = category;
        entry.textureId = (ImTextureID)(uintptr_t)tex.id;
        entry.size = ImVec2(16.0f, 16.0f);
        entry.loaded = true;

        auto [pairIt, inserted] = m_icons.try_emplace(key, std::move(entry));
        if (!inserted) {
            pairIt->second = std::move(entry);
        }
        return true;
    }

    // Last resort: keep existing entry if it exists, otherwise mark as unloaded
    if (it != m_icons.end()) {
        return it->second.loaded;
    }
    return false;
}

bool IconManager::loadFromPath(const std::string& filepath) {
    Texture2D tex = LoadTexture(filepath.c_str());
    if (tex.id != 0) {
        SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);

        // Extract icon name from filename
        std::string name = std::filesystem::path(filepath).stem().string();
        std::string discat = IconCategoryToDir(static_cast<IconCategory>(0));

        IconEntry entry;
        entry.name = name;
        entry.category = IconCategory::General;
        entry.textureId = (ImTextureID)(uintptr_t)tex.id;
        entry.size = ImVec2(static_cast<float>(tex.width), static_cast<float>(tex.height));
        entry.loaded = true;

        auto [pairIt, inserted] = m_icons.try_emplace(name, std::move(entry));
        if (!inserted) {
            pairIt->second = std::move(entry);
        }
        return true;
    }
    return false;
}

const IconEntry& IconManager::GetIcon(IconName name, IconCategory category) const {
    std::string key = std::string(IconNameToString(name));
    auto it = m_icons.find(key);
    if (it != m_icons.end()) {
        return it->second;
    }
    // Return static null entry — but we need a way to access it.
    // For now, return the placeholder.
    // Note: This is a limitation; callers should check IsIconLoaded first.
    static IconEntry nullEntry = { "", IconCategory::General, nullptr, {0,0}, false };
    return nullEntry;
}

bool IconManager::IsIconLoaded(IconName name, IconCategory category) const {
    std::string key = std::string(IconNameToString(name));
    auto it = m_icons.find(key);
    return (it != m_icons.end() && it->second.loaded);
}

void IconManager::DrawIcon(IconName name, IconCategory category, ImVec2 position, ImVec2 size,
    ImU32 tint, ImGuiButtonFlags flags) {
    // Use registry to get display name and metadata
    const IconMetadata& meta = IconRegistry::getRegistry()[name];

    // If icon is not loaded, try to load it
    if (!IsIconLoaded(name, category)) {
        LoadIcon(name, category);
    }

    const IconEntry& entry = GetIcon(name, category);
    if (!entry.loaded || !entry.textureId) {
        // Render placeholder
        ImGui::SetCursorPos(position);
        // Draw gray placeholder rectangle
        ImGui::GetWindowDrawList()->AddRectFilled(position,
            ImVec2(position.x + size.x, position.y + size.y), tint);
        // Could also display text label
        ImGui::GetWindowDrawList()->AddText(position, tint, meta.displayName.c_str());
        return;
    }

    // Render the actual texture
    ImGui::SetCursorPos(position);
    ImGui::Image(entry.textureId, size, ImVec2(0, 0), ImVec2(1, 1),
        ImGui::ColorConvertU32ToFloat4(tint));
}

bool IconManager::DrawIconButton(IconName name, IconCategory category, ImVec2 size,
    ImGuiButtonFlags flags) {
    // Use registry to get display name
    const IconMetadata& meta = IconRegistry::getRegistry()[name];

    // If icon is not loaded, try to load it
    if (!IsIconLoaded(name, category)) {
        LoadIcon(name, category);
    }

    const IconEntry& entry = GetIcon(name, category);
    if (!entry.loaded || !entry.textureId) {
        // Render placeholder button
        ImGui::PushID(static_cast<int>(name));
        ImGui::Button("", size);
        ImGui::PopID();
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("%s", meta.displayName.c_str());
        }
        return false;
    }

    // Render the actual texture as a button
    ImGui::PushID(static_cast<int>(name));
    bool clicked = ImGui::ImageButton("", entry.textureId, size, ImVec2(0, 0), ImVec2(1, 1),
        ImVec4(0.0f, 0.0f, 0.0f, 0.0f), ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
    ImGui::PopID();
    if (clicked && ImGui::IsItemHovered()) {
        ImGui::SetTooltip("%s", meta.displayName.c_str());
    }
    return clicked;
}

void IconManager::DrawIconWithLabel(IconName name, IconCategory category, const char* label,
    ImVec2 iconSize, bool selected) {
    // Use registry to get display name and metadata
    const IconMetadata& meta = IconRegistry::getRegistry()[name];

    // If icon is not loaded, try to load it
    if (!IsIconLoaded(name, category)) {
        LoadIcon(name, category);
    }

    const IconEntry& entry = GetIcon(name, category);

    // Begin group with ImGui ID scoping
    ImGui::PushID(static_cast<int>(name));

    // Determine button size
    ImVec2 finalSize = iconSize;
    if (finalSize.x == 0.0f && finalSize.y == 0.0f) {
        finalSize = entry.size;
    }

    // Render icon
    ImGui::SetCursorPosX(ImGui::GetCursorPosX());
    if (!entry.loaded || !entry.textureId) {
        // Draw placeholder
        const ImVec2 cursorScreen = ImGui::GetCursorScreenPos();
        ImGui::GetWindowDrawList()->AddRectFilled(cursorScreen,
            ImVec2(cursorScreen.x + finalSize.x, cursorScreen.y + finalSize.y),
            selected ? IM_COL32(255, 215, 0, 255) : IM_COL32(82, 82, 82, 255));
    } else {
        ImGui::Image(entry.textureId, finalSize, ImVec2(0, 0), ImVec2(1, 1));
    }

    // Render label
    ImGui::SameLine();
    if (selected) {
        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 215, 0, 255));
        ImGui::Text("%s", label ? label : meta.displayName.c_str());
        ImGui::PopStyleColor();
    } else {
        ImGui::Text("%s", label ? label : meta.displayName.c_str());
    }

    ImGui::PopID();
}

bool IconManager::IconTreeNode(const char* id, ImGuiTreeNodeFlags flags, IconName icon,
    const char* label) {
    // Use registry to get metadata
    const IconMetadata& meta = IconRegistry::getRegistry()[icon];

    // If icon is not loaded, try to load it
    if (!IsIconLoaded(icon, IconCategory::General)) {
        LoadIcon(icon, IconCategory::General);
    }

    const IconEntry& entry = GetIcon(icon, IconCategory::General);

    // Begin group with ImGui ID scoping
    ImGui::PushID(static_cast<int>(icon));

    // Build tree node flags
    ImGuiTreeNodeFlags nodeFlags = flags;
    if (!entry.loaded) {
        nodeFlags |= ImGuiTreeNodeFlags_NoTreePushOnOpen;
    }

    // Render tree node with icon
    bool opened = ImGui::TreeNodeEx(id, nodeFlags, "%s%s", 
        entry.loaded && entry.textureId ? "" : "##",
        label ? label : meta.displayName.c_str());

    // Render icon inside tree node if loaded
    if (entry.loaded && entry.textureId) {
        ImGui::SameLine();
        ImGui::Image(entry.textureId, ImVec2(16, 16), ImVec2(0, 0), ImVec2(1, 1));
    } else {
        // Draw placeholder
        const ImVec2 itemMin = ImGui::GetItemRectMin();
        ImGui::GetWindowDrawList()->AddRectFilled(itemMin,
            ImVec2(itemMin.x + 16.0f, itemMin.y + 16.0f), IM_COL32(82, 82, 82, 255));
    }

    ImGui::PopID();
    return opened;
}

bool IconManager::IconSmallButton(IconName name, IconCategory category) {
    // Use registry to get display name
    const IconMetadata& meta = IconRegistry::getRegistry()[name];

    // If icon is not loaded, try to load it
    if (!IsIconLoaded(name, category)) {
        LoadIcon(name, category);
    }

    const IconEntry& entry = GetIcon(name, category);
    if (!entry.loaded || !entry.textureId) {
        // Render placeholder small button
        ImGui::PushID(static_cast<int>(name));
        ImGui::Button("", ImVec2(16, 16));
        ImGui::PopID();
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("%s", meta.displayName.c_str());
        }
        return false;
    }

    // Render the actual texture as a small button
    ImGui::PushID(static_cast<int>(name));
    bool clicked = ImGui::ImageButton("", entry.textureId, ImVec2(16, 16), ImVec2(0, 0), ImVec2(1, 1),
        ImVec4(0.0f, 0.0f, 0.0f, 0.0f), ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
    ImGui::PopID();
    if (clicked && ImGui::IsItemHovered()) {
        ImGui::SetTooltip("%s", meta.displayName.c_str());
    }
    return clicked;
}

std::string IconManager::GetIconPath(IconName name, IconCategory category) const {
    // Use registry to get asset filename
    const IconMetadata& meta = IconRegistry::getRegistry()[name];
    if (!meta.assetFilename.empty()) {
        return m_basePath + "/" + IconCategoryToDir(category) + "/" + meta.assetFilename + ".png";
    }
    // Fallback: construct from name
    std::string basename = IconNameToString(name);
    return m_basePath + "/" + IconCategoryToDir(category) + "/" + basename + ".png";
}

std::vector<IconName> IconManager::GetIconNames(IconCategory category) const {
    // Return all icon names that belong to this category based on registry
    std::vector<IconName> result;
    const auto& registry = IconRegistry::getRegistry();
    for (const auto& pair : registry) {
        if (pair.second.category == category) {
            result.push_back(pair.first);
        }
    }
    return result;
}

// ---------------------------------------------------------------------
// Convenience inline functions
// ---------------------------------------------------------------------

inline void DrawIcon(IconManager& mgr, IconName name, IconCategory category,
    ImVec2 position, ImVec2 size, ImU32 tint, ImGuiButtonFlags flags) {
    mgr.DrawIcon(name, category, position, size, tint, flags);
}

inline bool DrawIconButton(IconManager& mgr, IconName name, IconCategory category,
    ImVec2 size, ImGuiButtonFlags flags) {
    return mgr.DrawIconButton(name, category, size, flags);
}

inline void DrawIconWithLabel(IconManager& mgr, IconName name, IconCategory category,
    const char* label, ImVec2 iconSize, bool selected) {
    mgr.DrawIconWithLabel(name, category, label, iconSize, selected);
}

inline bool IconTreeNode(IconManager& mgr, const char* id, ImGuiTreeNodeFlags flags,
    IconName icon, const char* label) {
    return mgr.IconTreeNode(id, flags, icon, label);
}

inline bool IconSmallButton(IconManager& mgr, IconName name, IconCategory category) {
    return mgr.IconSmallButton(name, category);
}

} // namespace Engine::EditorUI
