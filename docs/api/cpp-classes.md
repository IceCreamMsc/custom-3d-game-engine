# C++ class reference

## `Engine::Application`

**Header:** `Engine/Core/Application.h`

```cpp
Application();
~Application();

void Run();

void InitializeFrameState();
bool EnterPlayModeInternal();
void ExitPlayModeInternal();

void RenderMenuBar();
void RenderPopups();
void RenderWorkspaceHeader();
void RenderToolbar();
void RenderCenterWorkspace();
void RenderRightColumn();
void RenderBottomPanel();

void SaveSceneInternal(const std::string& path);
void OpenSceneInternal(const std::string& path);
void CreateNewSceneInternal();

Copy and copy assignment are deleted.
```

## `Engine::Scene`

**Header:** `Engine/Scene/Scene.h`

```cpp
explicit Scene(std::string name = "Untitled");
const std::string& GetName() const;
void SetName(std::string name);
const std::vector<GameObject>& GetObjects() const;
GameObject& CreateObject(ObjectType type, std::string name);
bool AddObject(GameObject object);
bool RemoveObject(std::uint64_t id);
GameObject* FindObject(std::uint64_t id);
const GameObject* FindObject(std::uint64_t id) const;
```

`CreateObject` throws `std::overflow_error` if IDs overflow.

## `Engine::SceneSerializer`

```cpp
static bool Save(
    const Scene& scene,
    const std::filesystem::path& path,
    std::string& error);

static bool Load(
    const std::filesystem::path& path,
    Scene& scene,
    std::string& error);
```

On load failure, the destination scene is not replaced.

## `Engine::ScriptRuntime`

```cpp
ScriptRuntime(
    Scene& scene,
    InputQuery keyDown,
    InputQuery keyPressed,
    LogOutput logOutput = {});

bool Start(std::string& error);
bool Update(float deltaTime, std::string& error);
void Stop();

static bool ValidateSource(
    const std::string& source,
    const std::string& chunkName,
    std::string& error);
```

Copy and copy assignment are deleted.

## `Engine::EditorUI::LuaScriptWorkspace`

**Header:** `Engine/EditorUI/LuaScriptWorkspace.h`

Key methods:

```cpp
LuaScriptDocument* OpenFile(path, error);
LuaScriptDocument& OpenSceneScript(objectId, name, source);
LuaScriptDocument* CreateFile(path, source, error);
bool SaveActive(error);
bool SaveDocument(document, error);
bool SaveDocumentAs(document, path, error);
bool Reload(document, error);
void MarkSaved(document);
```
