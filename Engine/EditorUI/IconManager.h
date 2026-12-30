#pragma once

#include "Engine/EditorUI/EditorTheme.h"

#include <unordered_map>
#include <string>
#include <variant>
#include <memory>

namespace Engine::EditorUI {

/// @brief Category of icon assets.
enum class IconCategory {
    Toolbar,
    Objects,
    Components,
    ContentBrowser,
    General,
    Count
};

/// @brief Semantic icon name within a category.
enum class IconName {
    // --- Toolbar icons (15) ---
    ToolbarSave, ToolbarUndo, ToolbarRedo, ToolbarSelect, ToolbarMove,
    ToolbarRotate, ToolbarScale, ToolbarPlay, ToolbarPause, ToolbarStop,
    ToolbarAdd, ToolbarDelete, ToolbarSearch, ToolbarRefresh, ToolbarSettings,

    // --- Object icons (12) ---
    ObjectCube, ObjectSphere, ObjectPlane, ObjectCylinder, ObjectCone,
    ObjectCamera, ObjectLightDir, ObjectLightPoint, ObjectLightSpot,
    ObjectEmpty, ObjectGrid, ObjectAxis,

    // --- Component icons (14) ---
    ComponentMeshRenderer, ComponentCamera, ComponentLight,
    ComponentRigidBody, ComponentCollider, ComponentScript, ComponentColliderBox,
    ComponentColliderSphere, ComponentColliderCapsule, ComponentAudioSource,
    ComponentParticleSystem, ComponentAnimation, ComponentTrigger,

    // --- Content Browser icons (20) ---
    ContentFolder, ContentFile, ContentLuaScript, ContentTexture, ContentMaterial,
    ContentMesh, ContentPrefab, ContentScene, ContentAudio, ContentFont,
    ContentScript, ContentImage, ContentModel, ContentAnimationClip,
    ContentProject, ContentRoot, ContentSearch, ContentNew, ContentDelete,

    // --- General icons (18) ---
    GeneralWarning, GeneralError, GeneralSuccess, GeneralInfo, GeneralQuestion,
    GeneralSearch, GeneralFilter, GeneralSortAsc, GeneralSortDesc,
    GeneralRefresh, GeneralSettings, GeneralAbout, GeneralHelp, GeneralClose,
    GeneralMinimize, GeneralMaximize, GeneralRestore, GeneralDisconnect
};

/// @brief Represents a loaded icon with its texture and metadata.
struct IconEntry {
    std::string name;
    IconCategory category;
    ImTextureID textureId{ nullptr };
    ImVec2 size{ 0.0f, 0.0f };
    bool loaded = false;
};

/// @brief Central icon manager for loading, caching, and providing icons.
/// Compatible with raylib + rlImGui + ImGui workflow.
class IconManager {
public:
    IconManager();
    ~IconManager() = default;

    /// @brief Get the singleton instance.
    static IconManager& GetInstance();

    /// @brief Initialize the icon manager (load fonts, prepare paths).
    void Initialize();

    /// @@brief Shutdown and unload all textures.
    void Shutdown();

    /// @brief Load an icon by name and category. Returns true if successful.
    bool LoadIcon(IconName name, IconCategory category);

    /// @brief Get a loaded icon entry.
    const IconEntry& GetIcon(IconName name, IconCategory category) const;

    /// @brief Check if an icon is loaded.
    bool IsIconLoaded(IconName name, IconCategory category) const;

    /// @brief Render an icon at the given position with the given size.
    void DrawIcon(IconName name, IconCategory category, ImVec2 position, ImVec2 size,
        ImU32 tint = IM_COL32_WHITE, ImGuiButtonFlags flags = 0);

    /// @brief Render an icon as an ImGui button.
    bool DrawIconButton(IconName name, IconCategory category, ImVec2 size,
        ImGuiButtonFlags flags = 0);

    /// @brief Render an icon inline with text.
    void DrawIconWithLabel(IconName name, IconCategory category, const char* label,
        ImVec2 iconSize = ImVec2(16.0f, 16.f), bool selected = false);

    /// @brief Render an icon tree node with an icon in front of the label.
    bool IconTreeNode(const char* id, ImGuiTreeNodeFlags flags, IconName icon,
        const char* label);

    /// @brief Render a compact icon button matching SmallButton height.
    bool IconSmallButton(IconName name, IconCategory category);

    /// @brief Get the file path for an icon (for debugging / manual loading).
    std::string GetIconPath(IconName name, IconCategory category) const;

    /// @brief Get all icon names in a category.
    std::vector<IconName> GetIconNames(IconCategory category) const;

private:
    IconManager(const IconManager&) = delete;
    IconManager& operator=(const IconManager&) = delete;

    /// @brief Load an icon from file path.
    bool LoadIconFromPath(const std::string& filePath);

    /// @brief Convert IconName to string filename.
    std::string IconNameToFilename(IconName name) const;

    /// @brief Convert IconCategory to directory name.
    std::string IconCategoryToDir(IconCategory category) const;

    /// @brief Map of loaded icons: key = category + name.
    std::unordered_map<std::string, IconEntry> m_icons;

    /// @brief Base path for icon assets.
    std::string m_basePath;

    /// @brief Default placeholder icon (missing icon).
    IconEntry m_placeholder;
};

/// @brief Convenience functions for drawing icons in UI.

inline void DrawIcon(IconManager& mgr, IconName name, IconCategory category,
    ImVec2 position, ImVec2 size, ImU32 tint = IM_COL32_WHITE, ImGuiButtonFlags flags = 0) {
    mgr.DrawIcon(name, category, position, size, tint, flags);
}

inline bool DrawIconButton(IconManager& mgr, IconName name, IconCategory category,
    ImVec2 size, ImGuiButtonFlags flags = 0) {
    return mgr.DrawIconButton(name, category, size, flags);
}

inline void DrawIconWithLabel(IconManager& mgr, IconName name, IconCategory category,
    const char* label, ImVec2 iconSize = ImVec2(16.0f, 16.0f), bool selected = false) {
    mgr.DrawIconWithLabel(name, category, label, iconSize, selected);
}

inline bool IconTreeNode(IconManager& mgr, const char* id, ImGuiTreeNodeFlags flags,
    IconName icon, const char* label) {
    return mgr.IconTreeNode(id, flags, icon, label);
}

inline bool IconSmallButton(IconManager& mgr, IconName name, IconCategory category) {
    return mgr.IconSmallButton(name, category);
}

}
