#pragma once

#include "Engine/Scene/Scene.h"

#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

struct lua_State;
struct lua_Debug;

namespace Engine {

class ScriptRuntime {
public:
    using InputQuery = std::function<bool(const std::string&)>;
    using LogOutput = std::function<void(const std::string&)>;

    explicit ScriptRuntime(Scene& scene, InputQuery keyDown, InputQuery keyPressed,
        LogOutput logOutput = {});
    ~ScriptRuntime();

    ScriptRuntime(const ScriptRuntime&) = delete;
    ScriptRuntime& operator=(const ScriptRuntime&) = delete;

    bool Start(std::string& error);
    bool Update(float deltaTime, std::string& error);
    void Stop();
    static bool ValidateSource(const std::string& source,
        const std::string& chunkName, std::string& error);

private:
    struct Instance {
        std::uint64_t objectId = 0;
        lua_State* state = nullptr;
    };

    static ScriptRuntime* FromLua(lua_State* state);
    static int GetPosition(lua_State* state);
    static int SetPosition(lua_State* state);
    static int Translate(lua_State* state);
    static int GetRotation(lua_State* state);
    static int SetRotation(lua_State* state);
    static int GetScale(lua_State* state);
    static int SetScale(lua_State* state);
    static int IsKeyDown(lua_State* state);
    static int WasKeyPressed(lua_State* state);
    static int Print(lua_State* state);
    static void InstructionLimit(lua_State* state, lua_Debug* debug);

    void RegisterApi(lua_State* state);
    bool CallLifecycle(Instance& instance, const char* functionName,
        float deltaTime, bool optional, std::string& error);
    static GameObject* CurrentObject(lua_State* state);

    Scene& m_scene;
    InputQuery m_keyDown;
    InputQuery m_keyPressed;
    LogOutput m_logOutput;
    std::vector<Instance> m_instances;
    std::uint64_t m_currentObjectId = 0;
};

}
