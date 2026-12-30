#pragma once

#include "Engine/EditorUI/EditorTheme.h"

#include <unordered_map>
#include <string>
#include <variant>
#include <memory>
#include <vector>

namespace Engine::EditorUI {

/// @brief Metadata for a registered icon.
struct IconMetadata {
    /// @brief Display name of the icon (for tooltips, labels).
    std::string displayName;
    /// @brief Category this icon belongs to.
    IconCategory category;
    /// @brief Asset filename (without extension).
    std::string assetFilename;
    /// @brief Light theme variant filename (optional).
    std::string lightVariant;
    /// @brief Dark theme variant filename (optional).
    std::string darkVariant;
    /// @brief Default display size in pixels.
    ImVec2 defaultSize{ 16.0f, 16.0f };
    /// @brief Tooltip text (optional).
    std::string tooltip;
    /// @brief Whether this icon is tintable (retains original colors).
    bool tintable = false;
    /// @brief Whether this icon is theme-aware.
    bool themeAware = false;
};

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

/// @brief Registry entry linking an IconName to its metadata.
struct IconRegistryEntry {
    IconName id;
    IconMetadata metadata;
    bool registered = false;
};

/// @brief Central icon registry for managing icon metadata and lookup.
/// Replaces fragile enum-position arithmetic with explicit semantic registration.
class IconRegistry {
public:
    IconRegistry() = default;

    /// @brief Register an icon with its metadata.
    /// @param name The semantic icon identifier.
    /// @param metadata The icon metadata (filename, display name, category, etc.).
    /// @return true if registration succeeded (no duplicate), false if already registered.
    bool registerIcon(IconName name, const IconMetadata& metadata);

    /// @brief Get metadata for a registered icon.
    /// @param name The icon identifier.
    /// @return const IconMetadata& if found, otherwise returns nullEntry().
    const IconMetadata& operator[](IconName name) const;

    /// @brief Look up icon metadata by name.
    /// @param name The icon identifier.
    /// @return Pointer to metadata, or nullptr if not found.
    const IconMetadata* find(IconName name) const;

    /// @brief Get metadata for an icon category.
    /// @param category The category to look up.
    /// @return Vector of metadata entries for icons in this category.
    std::vector<IconMetadata> getCategoryIcons(IconCategory category) const;

    /// @brief Get all registered icon names.
    /// @return Vector of all registered IconName values.
    std::vector<IconName> getAllNames() const;

    /// @brief Check if an icon is registered.
    /// @param name The icon identifier.
    /// @return true if the icon is registered.
    bool isRegistered(IconName name) const;

    /// @brief Get the default size for an icon.
    /// @param name The icon identifier.
    /// @return ImVec2 default size.
    ImVec2 getDefaultSize(IconName name) const;

    /// @brief Get the asset filename for an icon.
    /// @param name The icon identifier.
    /// @return Filename without extension, or empty if not found.
    std::string getAssetFilename(IconName name) const;

    /// @brief Get the display name for an icon.
    /// @param name The icon identifier.
    /// @return Display name, or generic name if not found.
    std::string getDisplayName(IconName name) const;

    /// @brief Get the tooltip for an icon.
    /// @param name The icon identifier.
    /// @return Tooltip text, or empty if not set.
    std::string getTooltip(IconName name) const;

    /// @brief Check if an icon is tintable.
    /// @param name The icon identifier.
    /// @return true if the icon retains its original colors.
    bool isTintable(IconName name) const;

    /// @brief Check if an icon is theme-aware.
    /// @param name The icon identifier.
    /// @return true if the icon has theme variants.
    bool isThemeAware(IconName name) const;

    /// @brief Get the light theme variant filename.
    /// @param name The icon identifier.
    /// @return Filename without extension, or empty if not set.
    std::string getLightVariant(IconName name) const;

    /// @brief Get the dark theme variant filename.
    /// @param name The icon identifier.
    /// @return Filename without extension, or empty if not set.
    std::string getDarkVariant(IconName name) const;

    /// @brief Get the category for an icon.
    /// @param name The icon identifier.
    /// @return IconCategory value.
    IconCategory getCategory(IconName name) const;

    /// @brief Get all icons that are tintable.
    /// @return Vector of tintable icon metadata.
    std::vector<IconMetadata> getTintableIcons() const;

    /// @brief Get all icons that are theme-aware.
    /// @return Vector of theme-aware icon metadata.
    std::vector<IconMetadata> getThemeAwareIcons() const;

    /// @brief Get the null/empty entry for error handling.
    static const IconMetadata& nullEntry();

    /// @brief Get the singleton registry instance.
    static IconRegistry& getRegistry();

private:
    std::unordered_map<IconName, IconMetadata> m_registry;
    static IconRegistry s_instance;
    IconMetadata m_nullEntry{ "", IconCategory::General, "", "", "", {16.f, 16.f}, "", false, false };
};

// Backward compatibility: map old Icon enum to new IconName
Engine::EditorUI::IconName OldIconToNew(Engine::EditorUI::Icon icon);

// Deprecated: Use IconRegistry::getAssetFilename() instead.
std::string GetIconFilename(Engine::EditorUI::IconName name, Engine::EditorUI::IconCategory category);

// Deprecated: Use IconRegistry instead.
std::string GetIconPath(Engine::EditorUI::IconName name, Engine::EditorUI::IconCategory category);

// Icon name string conversion (deprecated in favor of registry lookup)
std::string IconNameToString(Engine::EditorUI::IconName name);

// Category to directory name (deprecated in favor of registry)
std::string IconCategoryToDir(Engine::EditorUI::IconCategory category);

} // namespace Engine::EditorUI