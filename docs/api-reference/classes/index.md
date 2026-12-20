# C++ Class Reference

## `Engine::Application`

Declared in `Engine/Core/Application.h`.

```cpp
Application();
~Application();
void Run();
```

Copy construction and copy assignment are deleted.

## `Engine::Scene`

Declared in `Engine/Scene/Scene.h`.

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

`CreateObject` throws `std::overflow_error` if object IDs overflow.

## `Engine::SceneSerializer`

```cpp
static bool Save(const Scene& scene,
                 const std::filesystem::path& path,
                 std::string& error);
static bool Load(const std::filesystem::path& path,
                 Scene& scene,
                 std::string& error);
```

Load operates into a temporary scene and does not replace the destination on failure.

## `Engine::ScriptRuntime`

```cpp
using InputQuery = std::function<bool(const std::string&)>;
using LogOutput = std::function<void(const std::string&)>;

ScriptRuntime(Scene& scene, InputQuery keyDown, InputQuery keyPressed,
              LogOutput logOutput = {});
bool Start(std::string& error);
bool Update(float deltaTime, std::string& error);
void Stop();
static bool ValidateSource(const std::string& source,
                           const std::string& chunkName,
                           std::string& error);
```

Copy construction and copy assignment are deleted.

## `Engine::EditorUI::LuaScriptWorkspace`

See `Engine/EditorUI/LuaScriptWorkspace.h`.

Important methods:

```cpp
LuaScriptDocument* OpenFile(path, error);
LuaScriptDocument& OpenSceneScript(objectId, name, source);
LuaScriptDocument* CreateFile(path, source, error);
bool SaveActive(error);
bool SaveActiveAs(path, error);
bool Reload(document, error);
bool SaveDocument(document, error);
bool SaveDocumentAs(document, path, error);
void MarkSaved(document);
```

## `Engine::EditorUI::LuaCodeEditor`

```cpp
LuaCodeEditor();
TextEditor& Widget();
const TextEditor& Widget() const;
static const std::vector<LuaApiEntry>& ApiReference();
static std::vector<std::string> CompletionCandidates(const std::string& context);
```
