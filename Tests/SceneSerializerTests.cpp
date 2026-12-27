#include "Engine/Serialization/SceneSerializer.h"
#include "Engine/Scripting/ScriptRuntime.h"

#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace {

bool Check(bool condition, const char* message) {
    if (!condition) {
        std::cerr << message << '\n';
        return false;
    }
    return true;
}

struct TempDirectoryCleanup {
    std::filesystem::path path;

    ~TempDirectoryCleanup() {
        std::error_code error;
        std::filesystem::remove_all(path, error);
    }
};

}

int main() {
    const std::filesystem::path testDirectory =
        std::filesystem::temp_directory_path() /
        ("custom-3d-game-engine-scene-tests-" +
            std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    const std::filesystem::path scenePath = testDirectory / "roundtrip.scene.json";
    const std::filesystem::path invalidPath = testDirectory / "invalid.scene.json";
    const TempDirectoryCleanup cleanup{testDirectory};

    Engine::Scene source("Round trip");
    Engine::GameObject& cube = source.CreateObject(Engine::ObjectType::Cube, "Player");
    const std::uint64_t cubeId = cube.id;
    cube.transform.position = {1.25f, -2.0f, 3.5f};
    cube.transform.rotation = {10.0f, 20.0f, 30.0f};
    cube.transform.scale = {2.0f, 1.0f, 0.5f};
    cube.meshRenderer.tint = {40, 120, 220, 255};
    cube.meshRenderer.receiveShadows = false;
    cube.hasCamera = true;
    cube.camera.primary = true;
    cube.camera.fieldOfView = 72.0f;
    cube.camera.nearClip = 0.2f;
    cube.camera.farClip = 250.0f;
    cube.hasLight = true;
    cube.light.type = Engine::LightType::Spot;
    cube.light.color = {255, 180, 90, 255};
    cube.light.intensity = 4.5f;
    cube.light.range = 18.0f;
    cube.light.innerConeAngle = 12.0f;
    cube.light.outerConeAngle = 28.0f;
    cube.hasRigidBody = true;
    cube.rigidBody.kinematic = true;
    cube.rigidBody.useGravity = false;
    cube.rigidBody.mass = 3.0f;
    cube.rigidBody.linearDamping = 0.12f;
    cube.rigidBody.angularDamping = 0.22f;
    cube.hasCollider = true;
    cube.collider.shape = Engine::ColliderShape::Capsule;
    cube.collider.center = {0.0f, 0.75f, 0.0f};
    cube.collider.radius = 0.35f;
    cube.collider.height = 1.8f;
    cube.collider.isTrigger = true;
    cube.hasScript = true;
    cube.script.sourcePath = "Scripts/player.lua";
    cube.script.source =
        "function update(dt)\n"
        "    game.translate(dt, 0, 0)\n"
        "end\n";
    Engine::GameObject& sphere = source.CreateObject(Engine::ObjectType::Sphere, "Pickup");
    sphere.transform.position = {-4.0f, 0.0f, 2.0f};

    std::string error;
    const bool saved = Engine::SceneSerializer::Save(source, scenePath, error);
    if (!Check(saved, error.c_str())) return 1;

    Engine::Scene loaded("Unchanged");
    const bool opened = Engine::SceneSerializer::Load(scenePath, loaded, error);
    if (!Check(opened, error.c_str())) return 1;
    if (!Check(loaded.GetName() == "Round trip", "Scene name did not survive serialization.")) return 1;
    if (!Check(loaded.GetObjects().size() == 2, "Scene object count did not survive serialization.")) return 1;

    const Engine::GameObject* loadedCube = loaded.FindObject(cubeId);
    if (!Check(loadedCube != nullptr, "Serialized object ID was not preserved.")) return 1;
    if (!Check(loadedCube->name == "Player" && loadedCube->type == Engine::ObjectType::Cube,
            "Serialized object properties were not preserved.")) return 1;
    if (!Check(std::fabs(loadedCube->transform.position.y + 2.0f) < 0.0001f &&
            std::fabs(loadedCube->transform.rotation.z - 30.0f) < 0.0001f &&
            std::fabs(loadedCube->transform.scale.x - 2.0f) < 0.0001f,
            "Serialized transform values were not preserved.")) return 1;
    if (!Check(loadedCube->hasMeshRenderer && loadedCube->meshRenderer.tint.b == 220 &&
            !loadedCube->meshRenderer.receiveShadows,
            "Serialized mesh renderer settings were not preserved.")) return 1;
    if (!Check(loadedCube->hasCamera && loadedCube->camera.primary &&
            std::fabs(loadedCube->camera.fieldOfView - 72.0f) < 0.0001f &&
            std::fabs(loadedCube->camera.farClip - 250.0f) < 0.0001f,
            "Serialized camera settings were not preserved.")) return 1;
    if (!Check(loadedCube->hasLight && loadedCube->light.type == Engine::LightType::Spot &&
            std::fabs(loadedCube->light.intensity - 4.5f) < 0.0001f &&
            std::fabs(loadedCube->light.outerConeAngle - 28.0f) < 0.0001f,
            "Serialized light settings were not preserved.")) return 1;
    if (!Check(loadedCube->hasRigidBody && loadedCube->rigidBody.kinematic &&
            !loadedCube->rigidBody.useGravity &&
            std::fabs(loadedCube->rigidBody.mass - 3.0f) < 0.0001f,
            "Serialized rigid body settings were not preserved.")) return 1;
    if (!Check(loadedCube->hasCollider && loadedCube->collider.shape == Engine::ColliderShape::Capsule &&
            loadedCube->collider.isTrigger &&
            std::fabs(loadedCube->collider.center.y - 0.75f) < 0.0001f &&
            std::fabs(loadedCube->collider.height - 1.8f) < 0.0001f,
            "Serialized collider settings were not preserved.")) return 1;
    if (!Check(loadedCube->hasScript && loadedCube->script.enabled &&
            loadedCube->script.sourcePath == "Scripts/player.lua" &&
            loadedCube->script.source ==
                "function update(dt)\n"
                "    game.translate(dt, 0, 0)\n"
                "end\n",
            "Serialized script source or path was not preserved.")) return 1;

    const std::filesystem::path legacyPath = testDirectory / "legacy.scene.json";
    {
        std::ofstream legacy(legacyPath);
        legacy << R"({"version":1,"name":"Legacy","objects":[{"id":1,"name":"Old Cube","type":"Cube","transform":{"position":[0,0,0],"rotation":[0,0,0],"scale":[1,1,1]}}]})";
    }
    Engine::Scene legacyScene;
    if (!Check(Engine::SceneSerializer::Load(legacyPath, legacyScene, error),
            "Version 1 scenes should remain loadable.")) return 1;
    if (!Check(legacyScene.GetObjects().size() == 1 &&
            !legacyScene.GetObjects().front().hasCamera,
            "Version 1 scene defaults were not initialized.")) return 1;

    Engine::Scene scriptedScene("Script runtime");
    Engine::GameObject& scriptedObject =
        scriptedScene.CreateObject(Engine::ObjectType::Empty, "Mover");
    scriptedObject.hasScript = true;
    scriptedObject.script.source =
        "function start()\n"
        "    print(\"script started\", 7)\n"
        "    game.set_position(1, 2, 3)\n"
        "end\n"
        "function update(dt)\n"
        "    if input.is_down(\"W\") then game.translate(dt * 2, 0, 0) end\n"
        "    if input.was_pressed(\"SPACE\") then game.set_rotation(0, 90, 0) end\n"
        "end\n";
    std::vector<std::string> scriptLogs;
    Engine::ScriptRuntime runtime(scriptedScene,
        [](const std::string& key) { return key == "W"; },
        [](const std::string& key) { return key == "SPACE"; },
        [](const std::string&) { return false; },
        [&scriptLogs](const std::string& message) { scriptLogs.push_back(message); });
    if (!Check(runtime.Start(error), error.c_str())) return 1;
    if (!Check(scriptLogs.size() == 1 && scriptLogs.front() == "script started\t7",
            "Lua print output was not forwarded to the editor log.")) return 1;
    if (!Check(runtime.Update(0.5f, error), error.c_str())) return 1;
    const Engine::GameObject* movedObject = scriptedScene.FindObject(scriptedObject.id);
    if (!Check(movedObject != nullptr &&
            std::fabs(movedObject->transform.position.x - 2.0f) < 0.0001f &&
            std::fabs(movedObject->transform.position.y - 2.0f) < 0.0001f &&
            std::fabs(movedObject->transform.rotation.y - 90.0f) < 0.0001f,
            "Lua lifecycle, transform, or input bindings did not run.")) return 1;

    const std::filesystem::path externalScriptPath = testDirectory / "Scripts" / "external.lua";
    std::filesystem::create_directories(externalScriptPath.parent_path());
    {
        std::ofstream externalScript(externalScriptPath);
        externalScript << "function update(dt) game.translate(dt, 0, 0) end\n";
    }
    scriptedObject.script.sourcePath = externalScriptPath.string();
    if (!Check(runtime.Start(error), error.c_str())) return 1;
    if (!Check(runtime.Update(0.25f, error), error.c_str())) return 1;
    movedObject = scriptedScene.FindObject(scriptedObject.id);
    if (!Check(movedObject != nullptr &&
            std::fabs(movedObject->transform.position.x - 2.25f) < 0.0001f,
            "Lua runtime did not load source from the attached script file.")) return 1;
    scriptedObject.script.sourcePath.clear();

    Engine::Scene objectScene("Object API");
    Engine::GameObject& probe = objectScene.CreateObject(Engine::ObjectType::Cube, "Probe");
    probe.hasScript = true;
    probe.hasCamera = true;
    probe.hasLight = false;
    probe.script.source =
        "function start()\n"
        "    for _, name in ipairs({\"find_object\", \"get_object_name\", \"set_object_name\",\n"
        "            \"get_object_type\", \"set_object_type\", \"has_mesh_renderer\", \"has_camera\",\n"
        "            \"has_light\", \"has_rigid_body\", \"has_collider\", \"has_script\", \"get_tag\"}) do\n"
        "        assert(type(object[name]) == \"function\", \"object.\" .. name .. \" is missing\")\n"
        "    end\n"
        "    assert(object.get_object_name() == \"Probe\")\n"
        "    assert(object.get_object_type() == \"Cube\")\n"
        "    assert(object.has_camera() == true)\n"
        "    assert(object.has_light() == false)\n"
        "    assert(object.has_script() == true)\n"
        "    object.set_object_name(\"Renamed\")\n"
        "    object.set_object_type(\"Sphere\")\n"
        "end\n";
    Engine::ScriptRuntime objectRuntime(objectScene,
        [](const std::string&) { return false; },
        [](const std::string&) { return false; },
        [](const std::string&) { return false; },
        [](const std::string&) {});
    const bool objectScriptStarted = objectRuntime.Start(error);
    if (!Check(objectScriptStarted, error.c_str())) return 1;
    if (!Check(probe.name == "Renamed" && probe.type == Engine::ObjectType::Sphere,
            "Lua object bindings did not change the attached object.")) return 1;

    if (!Check(Engine::ScriptRuntime::ValidateSource(
            "function update(dt) end\n", "valid.lua", error),
            "Valid Lua source was rejected by the syntax checker.")) return 1;
    if (!Check(!Engine::ScriptRuntime::ValidateSource(
            "function update(dt)\n    local = 1\nend\n", "invalid.lua", error) &&
            error.find("invalid.lua:2:") != std::string::npos,
            "Lua syntax diagnostics did not include filename and source line.")) return 1;

    scriptedObject.script.source = "function update(dt) while true do end end";
    if (!Check(runtime.Start(error), error.c_str())) return 1;
    if (!Check(!runtime.Update(0.016f, error) && !error.empty(),
            "Lua instruction budget did not stop an infinite update.")) return 1;
    scriptedObject.script.source = "while true do end";
    if (!Check(!runtime.Start(error) && !error.empty(),
            "Lua instruction budget did not stop an infinite script initializer.")) return 1;

    {
        std::ofstream invalid(invalidPath);
        invalid << R"({"version":1,"name":"Broken","objects":[{"id":1}]})";
    }
    const std::string previousName = loaded.GetName();
    const std::size_t previousObjectCount = loaded.GetObjects().size();
    if (!Check(!Engine::SceneSerializer::Load(invalidPath, loaded, error),
            "Malformed scene data should be rejected.")) return 1;
    if (!Check(loaded.GetName() == previousName && loaded.GetObjects().size() == previousObjectCount,
            "A failed load modified the current scene.")) return 1;
    if (!Check(!error.empty(), "A failed load did not provide an error message.")) return 1;
    return 0;
}
