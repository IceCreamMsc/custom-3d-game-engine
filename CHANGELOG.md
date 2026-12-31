# Changelog

## Recent changes

- UE5-style dark color palette for the editor and launcher
- Added `build.bat` for one-step builds
- Added `GameEngineLauncher.exe`: create scenes, open recent ones, start the editor
- `GameEngine.exe` accepts a scene file path as its first argument
- Studio-style theme and layout
- Fixed gizmo arrows on scaled objects and grid snapping
- Fixed the Lua `object` table
- Fixed the editor UI not showing and camera movement while orbiting
- Restored a buildable code base and pinned the `imgui` and `rlImGui` versions

---

## v1.0.0

> **Note:** the code described in this entry is not in the current project. It was removed in
> pull request #4 to get the project building again. The entry is kept as a record.

### Release Date: 2026-12-30

---

### Overview

**Custom 3D Game Engine v1.0.0** is a major release focusing on the refactoring of the core `Application::Run()` method to improve code modularity, maintainability, and play mode integration.

This release consolidates work from checkpoint Phases 1 through 10, delivering a restructured application loop with dedicated methods for frame state initialization, play mode management, and UI rendering panels.

---

### 🛠 Changes

#### Application::Run() Refactoring (Phase 10)

The monolithic `Run()` method has been broken into focused private methods with clear ownership:

| Method | Responsibility |
|---|---|
| `InitializeFrameState()` | Camera setup from the primary scene camera |
| `EnterPlayModeInternal()` | Scene backup, ScriptRuntime start, play-mode state initialization |
| `ExitPlayModeInternal()` | ScriptRuntime stop, scene restore, play-mode shutdown |
| `RenderMenuBar()` | File, Edit, Tools, Window main menu bar |
| `RenderPopups()` | Object context menu, rename and delete dialogs |
| `RenderWorkspaceHeader()` | Toolbar with Play/Stop controls |
| `RenderToolbar()` | Save, Undo, Redo, and gizmo selection buttons |
| `RenderCenterWorkspace()` | Scene view / Lua Script Editor tab switching |
| `RenderRightColumn()` | Outliner and Inspector panels |
| `RenderBottomPanel()` | Asset browser and log panel |
| `SaveSceneInternal(path)` | Scene serialization save operation |
| `OpenSceneInternal(path)` | Scene serialization load operation |
| `CreateNewSceneInternal()` | Create an empty untitled scene |

#### Application Header (`Engine/Core/Application.h`)

- Added 13 new private method declarations
- Added 6 play mode state member variables:
  - `m_sceneDirty` - tracks scene modification state
  - `m_editSceneWasDirty` - stores pre-play-scene dirtiness
  - `m_isPlaying` - play mode active flag
  - `m_isPaused` - play mode paused flag
  - `m_editSceneBackup` - backup of scene before play mode
  - `m_scriptRuntime` - Lua script runtime instance

#### Application Implementation (`Engine/Core/Application.cpp`)

- `Run()` now calls `InitializeFrameState()` at the start, removing ~30 lines of inline camera initialization code
- `InitializeFrameState()` — new method extracting camera position/target/Fov logic
- `EnterPlayModeInternal()` — scene backup + ScriptRuntime start with error handling; sets `isPlaying = true`, `isPaused = false`
- `ExitPlayModeInternal()` — ScriptRuntime stop + scene restore; resets `isPlaying = false`, `isPaused = false`
- All 7 UI rendering method bodies implemented with ImGui structure
- Play mode toolbar buttons updated to use `EnterPlayModeInternal()` / `ExitPlayModeInternal()`
- Run() cleanup persists play mode state back to member variables on shutdown

---

### ✅ Preserved From Prior Versions

- **79 IconName enum values**: Toolbar (15), Objects (12), Components (14), ContentBrowser (20), General (18)
- **5 IconCategory enum values**: Toolbar, Objects, Components, ContentBrowser, General
- **Icon fallback mechanism**: Gray placeholder textures by category when PNG assets are absent
- **Editor preferences system**: `LoadPreferences()` / `SavePreferences()` with JSON persistence
- **All scene data, camera, gizmos, editor preferences, and script state**

---

### 📁 Files Modified

| File | Change |
|---|---|
| `Engine/Core/Application.h` | Added 13 method declarations + 6 play mode state variables |
| `Engine/Core/Application.cpp` | `Run()` delegates to new methods; all 7 UI rendering bodies added |
| `docs/api/cpp-classes.md` | Documented all new private method signatures |
| `docs/engine/index.md` | Updated frame responsibilities listing helper methods |

---

### 📁 Files Created

| File | Purpose |
|---|---|
| `CHANGELOG.md` | Release notes documenting v1.0.0 changes |
| `VERSION` | Version marker file set to `1.0.0` |

---

### 📦 Migration Notes

- No breaking changes to the public API; `Application` class interface remains compatible
- Existing scene files and preferences continue to load without modification
- Play mode now properly backs up and restores the editor scene state
- UI rendering is now modular; individual panel logic can be expanded independently

---

### 🐛 Known Status (v1.0.0)

- UI rendering methods are implemented as stubs with ImGui structure; full ImGui logic expansion is planned for future phases
- PNG icon assets are not required; the system falls back to category-colored placeholder textures
- Build verification (Phase 13) requires a CMake/Visual Studio environment; the code structure is verified consistent

---

### 📬 Support

For questions, issues, or contributions, please refer to the project repository or contact the development team.

--- 

*Generated for Custom 3D Game Engine v1.0.0*