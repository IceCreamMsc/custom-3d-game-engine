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

/// @brief Executes attached Lua scripts and exposes engine callbacks to Lua.
///
/// ScriptRuntime owns the Lua states created during Play mode and closes them
/// in Stop(). It also stores non-owning references to the Scene and frame input
/// callbacks. Lua callbacks execute in the application frame thread.
class ScriptRuntime {
public:
    using InputQuery = std::function<bool(const std::string&)>;
    using LogOutput = std::function<void(const std::string&)>;

    ScriptRuntime(Scene& scene, InputQuery keyDown, InputQuery keyPressed,
        InputQuery keyReleased, LogOutput logOutput = {});
    ~ScriptRuntime();

    ScriptRuntime(const ScriptRuntime&) = delete;
    ScriptRuntime& operator=(const ScriptRuntime&) = delete;

    /// @brief Starts all enabled scripts and calls optional start() callbacks.
    /// @param error Receives a compiler, loader, or lifecycle error.
    /// @return true when every enabled script started successfully.
    bool Start(std::string& error);

    /// @brief Calls optional update(dt) callbacks for all active script states.
    /// @param deltaTime Non-negative finite elapsed time.
    /// @param error Receives the runtime error that stopped execution.
    /// @return true when all callbacks completed.
    bool Update(float deltaTime, std::string& error);

    /// @brief Stops execution and closes every owned Lua state.
    void Stop();

    /// @brief Parses Lua source without executing it.
    /// @param source Lua source text.
    /// @param chunkName Name used in diagnostics.
    /// @param error Receives a Lua parser error.
    /// @return true when the source can be loaded.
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
    static int GetFOV(lua_State* state);
    static int SetFOV(lua_State* state);
    static int GetNearClip(lua_State* state);
    static int SetNearClip(lua_State* state);
    static int GetFarClip(lua_State* state);
    static int SetFarClip(lua_State* state);
    static int IsPrimary(lua_State* state);
    static int SetPrimary(lua_State* state);
    static int IsKeyDown(lua_State* state);
    static int WasKeyPressed(lua_State* state);
    static int WasKeyReleased(lua_State* state);
    static int NewVector3(lua_State* state);
    static int findObject(lua_State* state);
    static int FindObjectByTag(lua_State* state);
    static int GetObjectName(lua_State* state);
    static int SetObjectName(lua_State* state);
    static int GetObjectType(lua_State* state);
    static int SetObjectType(lua_State* state);
    static int HasMeshRenderer(lua_State* state);
    static int HasCamera(lua_State* state);
    static int HasLight(lua_State* state);
    static int HasRigidBody(lua_State* state);
    static int HasCollider(lua_State* state);
    static int HasScript(lua_State* state);
    static int HasHealth(lua_State* state);
    static int GetHealth(lua_State* state);
    static int SetHealth(lua_State* state);
    static int GetScript(lua_State* state);
    static int SetScript(lua_State* state);
    static int GetTag(lua_State* state);
    static int SetTag(lua_State* state);
    static int GetLayer(lua_State* state);
    static int SetLayer(lua_State* state);
    static int GetActive(lua_State* state);
    static int SetActive(lua_State* state);
    static int GetVisible(lua_State* state);
    static int SetVisible(lua_State* state);
    static int GetEnabled(lua_State* state);
    static int SetEnabled(lua_State* state);
    static int GetStatic(lua_State* state);
    static int SetStatic(lua_State* state);
    static int GetKinematic(lua_State* state);
    static int SetKinematic(lua_State* state);
    static int GetMass(lua_State* state);
    static int SetMass(lua_State* state);
    static int GetFriction(lua_State* state);
    static int SetFriction(lua_State* state);
    static int GetBounciness(lua_State* state);
    static int SetBounciness(lua_State* state);
    static int GetGravity(lua_State* state);
    static int SetGravity(lua_State* state);
    static int GetTrigger(lua_State* state);
    static int SetTrigger(lua_State* state);
    
    static int Print(lua_State* state);
    static void InstructionLimit(lua_State* state, lua_Debug* debug);

    void RegisterApi(lua_State* state);
    bool CallLifecycle(Instance& instance, const char* functionName,
        float deltaTime, bool optional, std::string& error);
    static GameObject* CurrentObject(lua_State* state);

    Scene& m_scene;
    InputQuery m_keyDown;
    InputQuery m_keyPressed;
    InputQuery m_keyReleased;
    LogOutput m_logOutput;
    std::vector<Instance> m_instances;
    std::uint64_t m_currentObjectId = 0;
};

}
