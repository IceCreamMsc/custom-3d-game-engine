#include "Engine/Scripting/ScriptRuntime.h"

extern "C" {
#include "lua.h"
#include "lauxlib.h"
#include "lualib.h"
}

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iterator>
#include <utility>

namespace Engine {
namespace {

    // in the anonymous namespace in the .cpp
int PushVector3Table(lua_State* state, const Vector3& v) {
    lua_createtable(state, 0, 3);
    lua_pushnumber(state, v.x); lua_setfield(state, -2, "x");
    lua_pushnumber(state, v.y); lua_setfield(state, -2, "y");
    lua_pushnumber(state, v.z); lua_setfield(state, -2, "z");
    return 1;   // one value left on the stack
}

constexpr int LuaInstructionLimit = 200000;

struct InstructionBudget {
    int remaining = LuaInstructionLimit;
};

int UpvalueIndex(int index) {
    return LUA_REGISTRYINDEX - index;
}

/// @brief Registers a C++/Lua C function with a pointer to ScriptRuntime.
///
/// The pointer is stored as a Lua closure upvalue. Lua C functions use
/// FromLua() to recover it and access input callbacks, logging, and the Scene.
void PushRuntimeFunction(lua_State* state, ScriptRuntime* runtime, lua_CFunction function) {
    lua_pushlightuserdata(state, runtime);
    lua_pushcclosure(state, function, 1);
}

void PushVector3(lua_State* state, Vector3 value) {
    lua_pushnumber(state, value.x);
    lua_pushnumber(state, value.y);
    lua_pushnumber(state, value.z);
}

bool ReadFiniteNumber(lua_State* state, int index, float& value) {
    if (!lua_isnumber(state, index)) return false;
    const lua_Number number = lua_tonumber(state, index);
    if (!std::isfinite(number)) return false;
    value = static_cast<float>(number);
    return std::isfinite(value);
}

void PushFloat(lua_State* state, float value) {
    lua_pushnumber(state, value);
}

void PushBool(lua_State* state, bool value) {
    lua_pushboolean(state, value ? 1 : 0);
}

bool ReadBool(lua_State* state, int index, bool& value) {
    if (!lua_isboolean(state, index)) return false;
    value = lua_toboolean(state, index) != 0;
    return true;
}

void RemoveGlobal(lua_State* state, const char* name) {
    lua_pushnil(state);
    lua_setglobal(state, name);
}

/// @brief Loads the standard Lua libraries that scripts are allowed to use.
void RegisterSafeLibraries(lua_State* state) {
    luaL_requiref(state, LUA_TABLIBNAME, luaopen_table, 1);
    lua_pop(state, 1);
    luaL_requiref(state, LUA_STRLIBNAME, luaopen_string, 1);
    lua_pop(state, 1);
    luaL_requiref(state, LUA_MATHLIBNAME, luaopen_math, 1);
    lua_pop(state, 1);
    luaL_requiref(state, LUA_UTF8LIBNAME, luaopen_utf8, 1);
    lua_pop(state, 1);

    // Module loading and process/debugging APIs are intentionally unavailable.
    RemoveGlobal(state, "dofile");
    RemoveGlobal(state, "loadfile");
    RemoveGlobal(state, "load");
    RemoveGlobal(state, "require");
    RemoveGlobal(state, "collectgarbage");
}

}

ScriptRuntime::ScriptRuntime(Scene& scene, InputQuery keyDown, InputQuery keyPressed,
    InputQuery keyReleased, LogOutput logOutput)
    : m_scene(scene), m_keyDown(std::move(keyDown)), m_keyPressed(std::move(keyPressed)),
      m_keyReleased(std::move(keyReleased)), m_logOutput(std::move(logOutput)) {}

ScriptRuntime::~ScriptRuntime() {
    Stop();
}

bool ScriptRuntime::Start(std::string& error) {
    Stop();
    error.clear();

    // One independent Lua state is created for each enabled script component.
    // It prevents globals and lifecycle callbacks from leaking between objects.
    for (const GameObject& object : m_scene.GetObjects()) {
        if (!object.hasScript || !object.script.enabled) continue;

        Instance instance;
        instance.objectId = object.id;
        instance.state = luaL_newstate();
        if (instance.state == nullptr) {
            error = "Could not create a Lua state.";
            Stop();
            return false;
        }

        RegisterApi(instance.state);
        RegisterSafeLibraries(instance.state);

        m_instances.push_back(instance);
        Instance& stored = m_instances.back();
        m_currentObjectId = object.id;
        std::string source = object.script.source;
        std::string chunkName = object.name;
        if (!object.script.sourcePath.empty()) {
            std::ifstream scriptFile(object.script.sourcePath, std::ios::binary);
            if (!scriptFile) {
                error = "Could not open script '" + object.script.sourcePath + "' on '" +
                    object.name + "'.";
                Stop();
                return false;
            }
            source.assign(std::istreambuf_iterator<char>(scriptFile), std::istreambuf_iterator<char>());
            if (scriptFile.bad()) {
                error = "Could not read script '" + object.script.sourcePath + "' on '" +
                    object.name + "'.";
                Stop();
                return false;
            }
            chunkName = object.script.sourcePath;
        }
        if (chunkName.empty() || chunkName.front() != '@') chunkName.insert(chunkName.begin(), '@');
        if (luaL_loadbuffer(stored.state, source.data(),
                source.size(), chunkName.c_str()) != LUA_OK) {
            const char* message = lua_tostring(stored.state, -1);
            error = message == nullptr ? "Unknown Lua compile error." : message;
            Stop();
            return false;
        }
        InstructionBudget budget;
        *static_cast<InstructionBudget**>(lua_getextraspace(stored.state)) = &budget;
        lua_sethook(stored.state, InstructionLimit, LUA_MASKCOUNT, 1000);
        const int loadResult = lua_pcall(stored.state, 0, 0, 0);
        lua_sethook(stored.state, nullptr, 0, 0);
        *static_cast<InstructionBudget**>(lua_getextraspace(stored.state)) = nullptr;
        if (loadResult != LUA_OK) {
            const char* message = lua_tostring(stored.state, -1);
            error = message == nullptr ? "Unknown Lua script error." : message;
            Stop();
            return false;
        }
        if (!CallLifecycle(stored, "start", 0.0f, true, error)) {
            Stop();
            return false;
        }
    }

    m_currentObjectId = 0;
    return true;
}

bool ScriptRuntime::Update(float deltaTime, std::string& error) {
    error.clear();
    if (!std::isfinite(deltaTime) || deltaTime < 0.0f) {
        error = "Script update received an invalid delta time.";
        return false;
    }

    for (Instance& instance : m_instances) {
        if (!CallLifecycle(instance, "update", deltaTime, true, error)) return false;
    }
    m_currentObjectId = 0;
    return true;
}

void ScriptRuntime::Stop() {
    m_currentObjectId = 0;
    for (Instance& instance : m_instances) {
        if (instance.state != nullptr) lua_close(instance.state);
    }
    m_instances.clear();
}

bool ScriptRuntime::ValidateSource(
    const std::string& source, const std::string& chunkName, std::string& error) {
    error.clear();
    lua_State* state = luaL_newstate();
    if (state == nullptr) {
        error = "Could not create a Lua parser state.";
        return false;
    }

    std::string sourceName = chunkName;
    if (sourceName.empty() || sourceName.front() != '@') sourceName.insert(sourceName.begin(), '@');
    const int result = luaL_loadbuffer(state, source.data(), source.size(), sourceName.c_str());
    if (result != LUA_OK) {
        const char* message = lua_tostring(state, -1);
        error = message == nullptr ? "Unknown Lua syntax error." : message;
        lua_close(state);
        return false;
    }
    lua_close(state);
    return true;
}

ScriptRuntime* ScriptRuntime::FromLua(lua_State* state) {
    return static_cast<ScriptRuntime*>(lua_touserdata(state, UpvalueIndex(1)));
}

GameObject* ScriptRuntime::CurrentObject(lua_State* state) {
    ScriptRuntime* runtime = FromLua(state);
    return runtime == nullptr ? nullptr :
        runtime->m_scene.FindObject(runtime->m_currentObjectId);
}

int ScriptRuntime::GetPosition(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) return luaL_error(state, "script object no longer exists");
    PushVector3(state, object->transform.position);
    return 3;
}

int ScriptRuntime::SetPosition(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) return luaL_error(state, "script object no longer exists");
    Vector3 value;
    if (!ReadFiniteNumber(state, 1, value.x) ||
        !ReadFiniteNumber(state, 2, value.y) ||
        !ReadFiniteNumber(state, 3, value.z)) {
        return luaL_error(state, "game.set_position expects three finite numbers");
    }
    object->transform.position = value;
    return 0;
}

int ScriptRuntime::Translate(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) return luaL_error(state, "script object no longer exists");
    Vector3 delta;
    if (!ReadFiniteNumber(state, 1, delta.x) ||
        !ReadFiniteNumber(state, 2, delta.y) ||
        !ReadFiniteNumber(state, 3, delta.z)) {
        return luaL_error(state, "game.translate expects three finite numbers");
    }
    object->transform.position.x += delta.x;
    object->transform.position.y += delta.y;
    object->transform.position.z += delta.z;
    return 0;
}

int ScriptRuntime::GetRotation(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) return luaL_error(state, "script object no longer exists");
    PushVector3(state, object->transform.rotation);
    return 3;
}

int ScriptRuntime::SetRotation(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) return luaL_error(state, "script object no longer exists");
    Vector3 value;
    if (!ReadFiniteNumber(state, 1, value.x) ||
        !ReadFiniteNumber(state, 2, value.y) ||
        !ReadFiniteNumber(state, 3, value.z)) {
        return luaL_error(state, "game.set_rotation expects three finite numbers");
    }
    object->transform.rotation = value;
    return 0;
}

int ScriptRuntime::GetScale(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) return luaL_error(state, "script object no longer exists");
    PushVector3(state, object->transform.scale);
    return 3;
}

int ScriptRuntime::SetScale(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) return luaL_error(state, "script object no longer exists");
    Vector3 value;
    if (!ReadFiniteNumber(state, 1, value.x) ||
        !ReadFiniteNumber(state, 2, value.y) ||
        !ReadFiniteNumber(state, 3, value.z)) {
        return luaL_error(state, "game.set_scale expects three finite numbers");
    }
    object->transform.scale = value;
    return 0;
}

int ScriptRuntime::GetFOV(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) return luaL_error(state, "script object no longer exists");
    if (!object->hasCamera) return luaL_error(state, "selected object has no camera component");
    PushFloat(state, object->camera.fieldOfView);
    return 1;
}

int ScriptRuntime::SetFOV(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) return luaL_error(state, "script object no longer exists");
    if (!object->hasCamera) return luaL_error(state, "selected object has no camera component");
    float fov;
    if (!ReadFiniteNumber(state, 1, fov) || fov <= 0.0f || fov >= 180.0f) {
        return luaL_error(state, "game.set_fov expects a finite number between 0 and 180");
    }
    object->camera.fieldOfView = fov;
    return 0;
}

int ScriptRuntime::GetNearClip(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) return luaL_error(state, "script object no longer exists");
    if (!object->hasCamera) return luaL_error(state, "selected object has no camera component");
    PushFloat(state, object->camera.nearClip);
    return 1;
}

int ScriptRuntime::SetNearClip(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) return luaL_error(state, "script object no longer exists");
    if (!object->hasCamera) return luaL_error(state, "selected object has no camera component");
    float near_clip;
    if (!ReadFiniteNumber(state, 1, near_clip) || near_clip <= 0.0f) {
        return luaL_error(state, "game.set_near_clip expects a positive finite number");
    }
    object->camera.nearClip = near_clip;
    return 0;
}

int ScriptRuntime::GetFarClip(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) return luaL_error(state, "script object no longer exists");
    if (!object->hasCamera) return luaL_error(state, "selected object has no camera component");
    PushFloat(state, object->camera.farClip);
    return 1;
}

int ScriptRuntime::SetFarClip(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) return luaL_error(state, "script object no longer exists");
    if (!object->hasCamera) return luaL_error(state, "selected object has no camera component");
    float far_clip;
    if (!ReadFiniteNumber(state, 1, far_clip) || far_clip <= 0.0f) {
        return luaL_error(state, "game.set_far_clip expects a positive finite number");
    }
    object->camera.farClip = far_clip;
    return 0;
}

int ScriptRuntime::IsPrimary(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) return luaL_error(state, "script object no longer exists");
    if (!object->hasCamera) return luaL_error(state, "selected object has no camera component");
    PushBool(state, object->camera.primary);
    return 1;
}

int ScriptRuntime::SetPrimary(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) return luaL_error(state, "script object no longer exists");
    if (!object->hasCamera) return luaL_error(state, "selected object has no camera component");
    bool primary;
    if (!ReadBool(state, 1, primary)) {
        return luaL_error(state, "game.set_primary expects a boolean");
    }
    object->camera.primary = primary;
    return 0;
}

int ScriptRuntime::findObject(lua_State* state) {
    ScriptRuntime* runtime = FromLua(state);
    if (runtime == nullptr) return luaL_error(state, "game.find_object requires a runtime");
    // Optional ID parameter; if omitted, return nil
    if (lua_isnone(state, 1) || lua_isnil(state, 1)) {
        lua_pushnil(state);
        return 1;
    }
    if (!lua_isnumber(state, 1)) return luaL_error(state, "game.find_object expects an object ID");
    std::uint64_t id = static_cast<std::uint64_t>(lua_tointeger(state, 1));
    GameObject* object = runtime->m_scene.FindObject(id);
    if (object == nullptr) {
        lua_pushnil(state);
        return 1;
    }
    lua_pushinteger(state, static_cast<lua_Integer>(object->id));
    return 1;
}



int ScriptRuntime::IsKeyDown(lua_State* state) {
    ScriptRuntime* runtime = FromLua(state);
    if (runtime == nullptr || !lua_isstring(state, 1)) return luaL_error(state, "input.is_down expects a key name");
    const char* key = lua_tostring(state, 1);
    lua_pushboolean(state, runtime->m_keyDown && runtime->m_keyDown(key));
    return 1;
}

int ScriptRuntime::WasKeyPressed(lua_State* state) {
    ScriptRuntime* runtime = FromLua(state);
    if (runtime == nullptr || !lua_isstring(state, 1)) return luaL_error(state, "input.was_pressed expects a key name");
    const char* key = lua_tostring(state, 1);
    lua_pushboolean(state, runtime->m_keyPressed && runtime->m_keyPressed(key));
    return 1;
}

int ScriptRuntime::WasKeyReleased(lua_State* state) {
    ScriptRuntime* runtime = FromLua(state);
    if (runtime == nullptr || !lua_isstring(state, 1)) return luaL_error(state, "input.was_released expects a key name");
    const char* key = lua_tostring(state, 1);
    lua_pushboolean(state, runtime->m_keyReleased && runtime->m_keyReleased(key));
    return 1;
}

int ScriptRuntime::NewVector3(lua_State* state) {
    Vector3 v;
    if (!ReadFiniteNumber(state, 1, v.x) ||
        !ReadFiniteNumber(state, 2, v.y) ||
        !ReadFiniteNumber(state, 3, v.z)) {
        return luaL_error(state, "vec3 expects three finite numbers");
    }
    return PushVector3Table(state, v);
}



int ScriptRuntime::GetObjectName(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    lua_pushstring(state, object->name.c_str());
    return 1;
}

int ScriptRuntime::SetObjectName(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    if (!lua_isstring(state, 1)) {
        return luaL_error(state, "set_object_name expects a string");
    }
    object->name = lua_tostring(state, 1);
    return 0;
}

int ScriptRuntime::GetObjectType(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    lua_pushstring(state, Engine::ObjectTypeName(object->type));
    return 1;
}

int ScriptRuntime::SetObjectType(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    if (!lua_isstring(state, 1)) {
        return luaL_error(state, "set_object_type expects a string");
    }
    const char* typeName = lua_tostring(state, 1);
    object->type = Engine::ParseObjectType(typeName, object->type) ? object->type : Engine::ObjectType::Empty;
    // When object type changes, update dependent state
    // If transitioning to/from Empty, reset relevant components
    if (object->type == Engine::ObjectType::Empty) {
        object->hasMeshRenderer = false;
        object->hasCamera = false;
        object->hasLight = false;
        object->hasRigidBody = false;
        object->hasCollider = false;
        object->hasScript = false;
    }
    return 0;
}

int ScriptRuntime::HasMeshRenderer(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    lua_pushboolean(state, object->hasMeshRenderer);
    return 1;
}

int ScriptRuntime::HasCamera(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    lua_pushboolean(state, object->hasCamera);
    return 1;
}

int ScriptRuntime::HasLight(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    lua_pushboolean(state, object->hasLight);
    return 1;
}

int ScriptRuntime::HasRigidBody(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    lua_pushboolean(state, object->hasRigidBody);
    return 1;
}

int ScriptRuntime::HasCollider(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    lua_pushboolean(state, object->hasCollider);
    return 1;
}

int ScriptRuntime::HasScript(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    lua_pushboolean(state, object->hasScript);
    return 1;
}

int ScriptRuntime::HasHealth(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    lua_pushboolean(state, object->hasHealth);
    return 1;
}

int ScriptRuntime::GetHealth(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    // Health value is stored in the ScriptComponent when hasHealth is true
    if (object->hasHealth) {
        // Return the actual health value, clamped to valid range
        float health = object->script.health;  // Will be added to ScriptComponent
        health = std::max(0.0f, std::min(100.0f, health));
        lua_pushnumber(state, health);
    } else {
        lua_pushnumber(state, 0.0f);
    }
    return 1;
}

int ScriptRuntime::SetHealth(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    if (lua_isnumber(state, 1)) {
        float health = static_cast<float>(lua_tonumber(state, 1));
        // Validate health range [0, 100]
        health = std::max(0.0f, std::min(100.0f, health));
        object->hasHealth = true;
        object->script.health = health;
        object->script.enabled = true;
    } else {
        return luaL_error(state, "set_health expects a number");
    }
    return 0;
}

int ScriptRuntime::GetScript(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    // Return a table with script properties: enabled and sourcePath
    lua_newtable(state);
    lua_pushboolean(state, object->script.enabled);
    lua_setfield(state, -2, "enabled");
    lua_pushstring(state, object->script.sourcePath.c_str());
    lua_setfield(state, -2, "sourcePath");
    return 1;
}

int ScriptRuntime::SetScript(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    if (lua_istable(state, 1)) {
        // Read script properties from Lua table
        object->hasScript = true;
        object->script.enabled = true;
        // sourcePath is optional; if present, update it
        if (lua_getfield(state, 1, "sourcePath") != LUA_NOREF) {
            if (lua_isstring(state, -1)) {
                object->script.sourcePath = lua_tostring(state, -1);
            }
            lua_pop(state, 1);
        }
        // source is optional; if present, update it
        if (lua_getfield(state, 1, "source") != LUA_NOREF) {
            if (lua_isstring(state, -1)) {
                object->script.source = lua_tostring(state, -1);
            }
            lua_pop(state, 1);
        }
    } else if (lua_isstring(state, 1)) {
        object->hasScript = true;
        object->script.source = lua_tostring(state, 1);
        object->script.enabled = true;
    } else {
        return luaL_error(state, "set_script expects a table or string");
    }
    return 0;
}

int ScriptRuntime::GetTag(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    lua_pushstring(state, object->name.c_str());
    return 1;
}

int ScriptRuntime::SetTag(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    if (lua_isstring(state, 1)) {
        object->name = lua_tostring(state, 1);
    }
    return 0;
}

int ScriptRuntime::GetLayer(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    lua_pushinteger(state, object->layer);
    return 1;
}

int ScriptRuntime::SetLayer(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    if (lua_isnumber(state, 1)) {
        object->layer = static_cast<int>(lua_tointeger(state, 1));
    }
    return 0;
}

int ScriptRuntime::GetActive(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    lua_pushboolean(state, object->active);
    return 1;
}

int ScriptRuntime::SetActive(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    if (lua_isboolean(state, 1)) {
        object->active = lua_toboolean(state, 1);
        // When object becomes inactive, also set visible to false for consistency
        if (!object->active) {
            object->visible = false;
        }
    }
    return 0;
}

int ScriptRuntime::GetVisible(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    lua_pushboolean(state, object->visible);
    return 1;
}

int ScriptRuntime::SetVisible(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    if (lua_isboolean(state, 1)) {
        object->visible = lua_toboolean(state, 1);
        // When object is set to invisible, also set active to false for consistency
        if (!object->visible) {
            object->active = false;
        }
    }
    return 0;
}

int ScriptRuntime::GetEnabled(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    lua_pushboolean(state, object->script.enabled);
    return 1;
}

int ScriptRuntime::SetEnabled(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    if (lua_isboolean(state, 1)) {
        object->script.enabled = lua_toboolean(state, 1);
        // When script is disabled, also disable the health component if present
        if (!object->script.enabled && object->hasHealth) {
            object->hasHealth = false;
        }
    }
    return 0;
}

int ScriptRuntime::GetStatic(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    // Static state not explicitly stored; assume false
    lua_pushboolean(state, false);
    return 1;
}

int ScriptRuntime::SetStatic(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    // Static state not directly supported in current GameObject struct
    (void)state;
    return 0;
}

int ScriptRuntime::GetKinematic(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    if (object->hasRigidBody) {
        lua_pushboolean(state, object->rigidBody.kinematic);
    } else {
        lua_pushboolean(state, false);
    }
    return 1;
}

int ScriptRuntime::SetKinematic(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    if (lua_isboolean(state, 1)) {
        if (object->hasRigidBody) {
            object->rigidBody.kinematic = lua_toboolean(state, 1);
        }
    }
    return 0;
}

int ScriptRuntime::GetMass(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    if (object->hasRigidBody) {
        lua_pushnumber(state, object->rigidBody.mass);
    } else {
        lua_pushnumber(state, 0.0f);
    }
    return 1;
}

int ScriptRuntime::SetMass(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    if (lua_isnumber(state, 1)) {
        float mass;
        if (ReadFiniteNumber(state, 1, mass)) {
            if (object->hasRigidBody) {
                object->rigidBody.mass = mass;
            }
        }
    }
    return 0;
}

int ScriptRuntime::GetFriction(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    if (object->hasCollider) {
        lua_pushnumber(state, object->collider.friction);
    } else {
        lua_pushnumber(state, 0.5f);
    }
    return 1;
}

int ScriptRuntime::SetFriction(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    if (lua_isnumber(state, 1)) {
        float friction;
        if (ReadFiniteNumber(state, 1, friction)) {
            if (object->hasCollider) {
                object->collider.friction = friction;
            }
        }
    }
    return 0;
}

int ScriptRuntime::GetBounciness(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    if (object->hasCollider) {
        lua_pushnumber(state, object->collider.bounciness);
    } else {
        lua_pushnumber(state, 0.0f);
    }
    return 1;
}

int ScriptRuntime::SetBounciness(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    if (lua_isnumber(state, 1)) {
        float bounciness;
        if (ReadFiniteNumber(state, 1, bounciness)) {
            if (object->hasCollider) {
                object->collider.bounciness = bounciness;
            }
        }
    }
    return 0;
}

int ScriptRuntime::GetGravity(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    // Gravity not explicitly stored; return default
    lua_pushnumber(state, 9.81f);
    return 1;
}

int ScriptRuntime::SetGravity(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    // Gravity not directly supported in current GameObject struct
    (void)state;
    return 0;
}

int ScriptRuntime::GetTrigger(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    if (object->hasCollider) {
        lua_pushboolean(state, object->collider.isTrigger);
    } else {
        lua_pushboolean(state, false);
    }
    return 1;
}

int ScriptRuntime::SetTrigger(lua_State* state) {
    GameObject* object = CurrentObject(state);
    if (object == nullptr) {
        return luaL_error(state, "no current object");
    }
    if (lua_isboolean(state, 1)) {
        if (object->hasCollider) {
            object->collider.isTrigger = lua_toboolean(state, 1);
        }
    }
    return 0;
}

int ScriptRuntime::Print(lua_State* state) {
    ScriptRuntime* runtime = FromLua(state);
    if (runtime == nullptr || !runtime->m_logOutput) return 0;

    std::string message;
    const int argumentCount = lua_gettop(state);
    for (int argument = 1; argument <= argumentCount; ++argument) {
        if (argument > 1) message.push_back('\t');
        std::size_t length = 0;
        const char* text = luaL_tolstring(state, argument, &length);
        if (text != nullptr) message.append(text, length);
        lua_pop(state, 1);
    }
    runtime->m_logOutput(message);
    return 0;
}

void ScriptRuntime::InstructionLimit(lua_State* state, lua_Debug*) {
    auto* budget = *static_cast<InstructionBudget**>(lua_getextraspace(state));
    if (budget == nullptr) return;
    budget->remaining -= 1000;
    if (budget->remaining <= 0) luaL_error(state, "script exceeded the instruction limit");
}

void ScriptRuntime::RegisterApi(lua_State* state) {
    // --- Base Lua globals -------------------------------------------------

    luaL_requiref(state, LUA_GNAME, luaopen_base, 1);
    lua_pop(state, 1);
    PushRuntimeFunction(state, this, Print);
    lua_setglobal(state, "print");

    // --- game table: transform operations for the attached object ----------
    lua_newtable(state);
    PushRuntimeFunction(state, this, GetPosition);
    lua_setfield(state, -2, "get_position");
    PushRuntimeFunction(state, this, SetPosition);
    lua_setfield(state, -2, "set_position");
    PushRuntimeFunction(state, this, Translate);
    lua_setfield(state, -2, "translate");
    PushRuntimeFunction(state, this, GetRotation);
    lua_setfield(state, -2, "get_rotation");
    PushRuntimeFunction(state, this, SetRotation);
    lua_setfield(state, -2, "set_rotation");
    PushRuntimeFunction(state, this, GetScale);
    lua_setfield(state, -2, "get_scale");
    PushRuntimeFunction(state, this, SetScale);
    lua_setfield(state, -2, "set_scale");
    // --- game table: camera properties for the attached object -------------
    PushRuntimeFunction(state, this, GetFOV);
    lua_setfield(state, -2, "get_fov");
    PushRuntimeFunction(state, this, SetFOV);
    lua_setfield(state, -2, "set_fov");
    PushRuntimeFunction(state, this, GetNearClip);
    lua_setfield(state, -2, "get_near_clip");
    PushRuntimeFunction(state, this, SetNearClip);
    lua_setfield(state, -2, "set_near_clip");
    PushRuntimeFunction(state, this, GetFarClip);
    lua_setfield(state, -2, "get_far_clip");
    PushRuntimeFunction(state, this, SetFarClip);
    lua_setfield(state, -2, "set_far_clip");
    PushRuntimeFunction(state, this, IsPrimary);
    lua_setfield(state, -2, "is_primary");
    PushRuntimeFunction(state, this, SetPrimary);
    lua_setfield(state, -2, "set_primary");
    // --- game table: vector constructor -------------
    PushRuntimeFunction(state, this, NewVector3);
    lua_setfield(state, -2, "new_vector3");
    lua_setglobal(state, "game");
    

    // --- object table: object inspection and metadata --------------------
    lua_newtable(state);
    PushRuntimeFunction(state, this, findObject);
    lua_setfield(state, -2, "find_object");
    PushRuntimeFunction(state, this, GetObjectName);
    lua_setfield(state, -2, "get_object_name");
    PushRuntimeFunction(state, this, SetObjectName);
    lua_setfield(state, -2, "set_object_name");
    PushRuntimeFunction(state, this, GetObjectType);
    lua_setfield(state, -2, "get_object_type");
    PushRuntimeFunction(state, this, SetObjectType);
    lua_setfield(state, -2, "set_object_type");
    PushRuntimeFunction(state, this, HasMeshRenderer);
    lua_setfield(state, -2, "has_mesh_renderer");
    PushRuntimeFunction(state, this, HasCamera);
    lua_setfield(state, -2, "has_camera");
    PushRuntimeFunction(state, this, HasLight);
    lua_setfield(state, -2, "has_light");
    PushRuntimeFunction(state, this, HasRigidBody);
    lua_setfield(state, -2, "has_rigid_body");
    PushRuntimeFunction(state, this, HasCollider);
    lua_setfield(state, -2, "has_collider");
    PushRuntimeFunction(state, this, HasScript);
    lua_setfield(state, -2, "has_script");
    PushRuntimeFunction(state, this, HasHealth);
    lua_setfield(state, -2, "has_health");
    PushRuntimeFunction(state, this, GetHealth);
    lua_setfield(state, -2, "get_health");
    PushRuntimeFunction(state, this, SetHealth);
    lua_setfield(state, -2, "set_health");
    PushRuntimeFunction(state, this, GetScript);
    lua_setfield(state, -2, "get_script");
    PushRuntimeFunction(state, this, SetScript);
    lua_setfield(state, -2, "set_script");
    PushRuntimeFunction(state, this, GetTag);
    lua_setfield(state, -2, "get_tag");
    PushRuntimeFunction(state, this, SetTag);
    lua_setfield(state, -2, "set_tag");
    PushRuntimeFunction(state, this, GetLayer);
    lua_setfield(state, -2, "get_layer");
    PushRuntimeFunction(state, this, SetLayer);
    lua_setfield(state, -2, "set_layer");
    PushRuntimeFunction(state, this, GetActive);
    lua_setfield(state, -2, "get_active");
    PushRuntimeFunction(state, this, SetActive);
    lua_setfield(state, -2, "set_active");
    PushRuntimeFunction(state, this, GetVisible);
    lua_setfield(state, -2, "get_visible");
    PushRuntimeFunction(state, this, SetVisible);
    lua_setfield(state, -2, "set_visible");
    PushRuntimeFunction(state, this, GetEnabled);
    lua_setfield(state, -2, "get_enabled");
    PushRuntimeFunction(state, this, SetEnabled);
    lua_setfield(state, -2, "set_enabled");
    PushRuntimeFunction(state, this, GetStatic);
    lua_setfield(state, -2, "get_static");
    PushRuntimeFunction(state, this, SetStatic);
    lua_setfield(state, -2, "set_static");
    PushRuntimeFunction(state, this, GetKinematic);
    lua_setfield(state, -2, "get_kinematic");
    PushRuntimeFunction(state, this, SetKinematic);
    lua_setfield(state, -2, "set_kinematic");
    PushRuntimeFunction(state, this, GetMass);
    lua_setfield(state, -2, "get_mass");
    PushRuntimeFunction(state, this, SetMass);
    lua_setfield(state, -2, "set_mass");
    PushRuntimeFunction(state, this, GetFriction);
    lua_setfield(state, -2, "get_friction");
    PushRuntimeFunction(state, this, SetFriction);
    lua_setfield(state, -2, "set_friction");
    PushRuntimeFunction(state, this, GetBounciness);
    lua_setfield(state, -2, "get_bounciness");
    PushRuntimeFunction(state, this, SetBounciness);
    lua_setfield(state, -2, "set_bounciness");
    PushRuntimeFunction(state, this, GetGravity);
    lua_setfield(state, -2, "get_gravity");
    PushRuntimeFunction(state, this, SetGravity);
    lua_setfield(state, -2, "set_gravity");
    PushRuntimeFunction(state, this, GetTrigger);
    lua_setfield(state, -2, "get_trigger");
    PushRuntimeFunction(state, this, SetTrigger);
    lua_setfield(state, -2, "set_trigger");
    lua_setglobal(state, "object");

    // --- input table: frame state queried by the script --------------------
    lua_newtable(state);
    PushRuntimeFunction(state, this, IsKeyDown);
    lua_setfield(state, -2, "is_down");
    PushRuntimeFunction(state, this, WasKeyPressed);
    lua_setfield(state, -2, "was_pressed");
    PushRuntimeFunction(state, this, WasKeyReleased);
    lua_setfield(state, -2, "was_released");
    lua_setglobal(state, "input");
}

bool ScriptRuntime::CallLifecycle(Instance& instance, const char* functionName,
    float deltaTime, bool optional, std::string& error) {
    lua_State* state = instance.state;
    m_currentObjectId = instance.objectId;
    lua_getglobal(state, functionName);
    if (lua_isnil(state, -1) && optional) {
        lua_pop(state, 1);
        return true;
    }
    if (!lua_isfunction(state, -1)) {
        lua_pop(state, 1);
        error = std::string("Script lifecycle member '") + functionName + "' must be a function.";
        return false;
    }

    InstructionBudget budget;
    *static_cast<InstructionBudget**>(lua_getextraspace(state)) = &budget;
    lua_sethook(state, InstructionLimit, LUA_MASKCOUNT, 1000);
    const int argumentCount = std::string(functionName) == "update" ? 1 : 0;
    if (argumentCount != 0) lua_pushnumber(state, deltaTime);
    const int result = lua_pcall(state, argumentCount, 0, 0);
    lua_sethook(state, nullptr, 0, 0);
    *static_cast<InstructionBudget**>(lua_getextraspace(state)) = nullptr;
    if (result != LUA_OK) {
        const char* message = lua_tostring(state, -1);
        error = message == nullptr ? "Unknown Lua script error." : message;
        lua_pop(state, 1);
        return false;
    }
    return true;
}

}
