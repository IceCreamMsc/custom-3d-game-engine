#include "Engine/Serialization/SceneSerializer.h"

#include "nlohmann/json.hpp"

#include <cmath>
#include <fstream>
#include <unordered_set>
#include <utility>

namespace Engine {
namespace {

using Json = nlohmann::json;

Json ToJson(Vector3 value) {
    return Json::array({value.x, value.y, value.z});
}

Json ToJson(Color value) {
    return Json::array({value.r, value.g, value.b, value.a});
}

bool ReadVector3(const Json& value, Vector3& result) {
    if (!value.is_array() || value.size() != 3 ||
        !value[0].is_number() || !value[1].is_number() || !value[2].is_number()) {
        return false;
    }

    result = {value[0].get<float>(), value[1].get<float>(), value[2].get<float>()};
    return std::isfinite(result.x) && std::isfinite(result.y) && std::isfinite(result.z);
}

bool ReadColor(const Json& value, Color& result) {
    if (!value.is_array() || value.size() != 4) return false;
    for (const Json& channel : value) {
        if (!channel.is_number_integer()) return false;
        const int number = channel.get<int>();
        if (number < 0 || number > 255) return false;
    }
    result = {
        static_cast<unsigned char>(value[0].get<int>()),
        static_cast<unsigned char>(value[1].get<int>()),
        static_cast<unsigned char>(value[2].get<int>()),
        static_cast<unsigned char>(value[3].get<int>())
    };
    return true;
}

bool ReadFloat(const Json& object, const char* key, float& result) {
    if (!object.contains(key) || !object[key].is_number()) return false;
    result = object[key].get<float>();
    return std::isfinite(result);
}

bool ReadBool(const Json& object, const char* key, bool& result) {
    if (!object.contains(key) || !object[key].is_boolean()) return false;
    result = object[key].get<bool>();
    return true;
}

bool ReadComponents(const Json& value, GameObject& object) {
    // A component is enabled only after its complete JSON object passes validation.
    if (!value.is_object()) return false;

    if (value.contains("meshRenderer")) {
        const Json& component = value["meshRenderer"];
        if (!component.is_object() ||
            !ReadBool(component, "enabled", object.meshRenderer.enabled) ||
            !ReadColor(component.value("tint", Json{{120, 155, 190, 255}}), object.meshRenderer.tint) ||
            !ReadBool(component, "castShadows", object.meshRenderer.castShadows) ||
            !ReadBool(component, "receiveShadows", object.meshRenderer.receiveShadows)) return false;
        object.hasMeshRenderer = true;
    }
    if (value.contains("camera")) {
        const Json& component = value["camera"];
        if (!component.is_object() ||
            !ReadBool(component, "enabled", object.camera.enabled) ||
            !ReadBool(component, "primary", object.camera.primary) ||
            !ReadFloat(component, "fieldOfView", object.camera.fieldOfView) ||
            !ReadFloat(component, "nearClip", object.camera.nearClip) ||
            !ReadFloat(component, "farClip", object.camera.farClip) ||
            object.camera.fieldOfView <= 0.0f || object.camera.fieldOfView >= 180.0f ||
            object.camera.nearClip <= 0.0f || object.camera.farClip <= object.camera.nearClip) return false;
        object.hasCamera = true;
    }
    if (value.contains("light")) {
        const Json& component = value["light"];
        if (!component.is_object() || !component.contains("type") ||
            !component["type"].is_string() ||
            !ReadBool(component, "enabled", object.light.enabled) ||
            !ReadColor(component.value("color", Json()), object.light.color) ||
            !ReadFloat(component, "intensity", object.light.intensity) ||
            !ReadFloat(component, "range", object.light.range) ||
            !ReadFloat(component, "innerConeAngle", object.light.innerConeAngle) ||
            !ReadFloat(component, "outerConeAngle", object.light.outerConeAngle)) return false;
        const std::string type = component["type"].get<std::string>();
        if (type == "Directional") object.light.type = LightType::Directional;
        else if (type == "Point") object.light.type = LightType::Point;
        else if (type == "Spot") object.light.type = LightType::Spot;
        else return false;
        if (object.light.intensity < 0.0f || object.light.range <= 0.0f ||
            object.light.innerConeAngle < 0.0f || object.light.outerConeAngle > 90.0f ||
            object.light.innerConeAngle > object.light.outerConeAngle) return false;
        object.hasLight = true;
    }
    if (value.contains("rigidBody")) {
        const Json& component = value["rigidBody"];
        if (!component.is_object() ||
            !ReadBool(component, "enabled", object.rigidBody.enabled) ||
            !ReadBool(component, "kinematic", object.rigidBody.kinematic) ||
            !ReadBool(component, "useGravity", object.rigidBody.useGravity) ||
            !ReadFloat(component, "mass", object.rigidBody.mass) ||
            !ReadFloat(component, "linearDamping", object.rigidBody.linearDamping) ||
            !ReadFloat(component, "angularDamping", object.rigidBody.angularDamping) ||
            object.rigidBody.mass <= 0.0f || object.rigidBody.linearDamping < 0.0f ||
            object.rigidBody.angularDamping < 0.0f) return false;
        object.hasRigidBody = true;
    }
    if (value.contains("collider")) {
        const Json& component = value["collider"];
        if (!component.is_object() || !component.contains("shape") ||
            !component["shape"].is_string() ||
            !ReadBool(component, "enabled", object.collider.enabled) ||
            !ReadVector3(component.value("center", Json()), object.collider.center) ||
            !ReadVector3(component.value("size", Json()), object.collider.size) ||
            !ReadFloat(component, "radius", object.collider.radius) ||
            !ReadFloat(component, "height", object.collider.height) ||
            !ReadBool(component, "isTrigger", object.collider.isTrigger)) return false;
        const std::string shape = component["shape"].get<std::string>();
        if (shape == "Box") object.collider.shape = ColliderShape::Box;
        else if (shape == "Sphere") object.collider.shape = ColliderShape::Sphere;
        else if (shape == "Capsule") object.collider.shape = ColliderShape::Capsule;
        else return false;
        if (object.collider.size.x <= 0.0f || object.collider.size.y <= 0.0f ||
            object.collider.size.z <= 0.0f || object.collider.radius <= 0.0f ||
            object.collider.height <= 0.0f) return false;
        object.hasCollider = true;
    }
    if (value.contains("script")) {
        const Json& component = value["script"];
        if (!component.is_object() ||
            !ReadBool(component, "enabled", object.script.enabled) ||
            !component.contains("source") || !component["source"].is_string()) return false;
        object.script.source = component["source"].get<std::string>();
        if (component.contains("sourcePath")) {
            if (!component["sourcePath"].is_string()) return false;
            object.script.sourcePath = component["sourcePath"].get<std::string>();
        }
        object.hasScript = true;
    }
    // Read health component (stored within ScriptComponent)
    if (value.contains("health")) {
        const Json& healthComponent = value["health"];
        if (!healthComponent.is_object()) return false;
        if (!ReadBool(healthComponent, "enabled", object.health.enabled) ||
            !ReadFloat(healthComponent, "health", object.health.health)) return false;
        object.hasHealth = true;
    } else {
        object.hasHealth = false;
        object.health = {true, 100.0f};
    }
    // Read basic properties
    object.active = value.value("active", object.active);
    object.visible = value.value("visible", object.visible);
    object.layer = value.value("layer", object.layer);
    return true;
}

bool ReadObject(const Json& value, GameObject& object) {
    if (!value.is_object() || !value.contains("id") || !value["id"].is_number_unsigned() ||
        !value.contains("name") || !value["name"].is_string() ||
        !value.contains("type") || !value["type"].is_string() ||
        !value.contains("transform") || !value["transform"].is_object()) {
        return false;
    }

    object.id = value["id"].get<std::uint64_t>();
    object.name = value["name"].get<std::string>();
    if (!ParseObjectType(value["type"].get<std::string>(), object.type)) {
        return false;
    }
    object.hasMeshRenderer = object.type != ObjectType::Empty;

    const Json& transform = value["transform"];
    const bool validTransform = transform.contains("position") && ReadVector3(transform["position"], object.transform.position) &&
        transform.contains("rotation") && ReadVector3(transform["rotation"], object.transform.rotation) &&
        transform.contains("scale") && ReadVector3(transform["scale"], object.transform.scale);
    if (!validTransform) return false;
    return !value.contains("components") || ReadComponents(value["components"], object);
}

}

bool SceneSerializer::Save(const Scene& scene, const std::filesystem::path& path, std::string& error) {
    // The save format is assembled as a complete JSON document before opening
    // the destination, so serialization errors do not leave a partial in-memory scene.
    try {
        Json document = {
            {"version", 3},
            {"name", scene.GetName()},
            {"objects", Json::array()}
        };

        for (const GameObject& object : scene.GetObjects()) {
            Json components = Json::object();
            if (object.hasMeshRenderer) {
                components["meshRenderer"] = {
                    {"enabled", object.meshRenderer.enabled},
                    {"tint", ToJson(object.meshRenderer.tint)},
                    {"castShadows", object.meshRenderer.castShadows},
                    {"receiveShadows", object.meshRenderer.receiveShadows}
                };
            }
            if (object.hasCamera) {
                components["camera"] = {
                    {"enabled", object.camera.enabled},
                    {"primary", object.camera.primary},
                    {"fieldOfView", object.camera.fieldOfView},
                    {"nearClip", object.camera.nearClip},
                    {"farClip", object.camera.farClip}
                };
            }
            if (object.hasLight) {
                const char* lightType = object.light.type == LightType::Directional ? "Directional" :
                    object.light.type == LightType::Spot ? "Spot" : "Point";
                components["light"] = {
                    {"enabled", object.light.enabled},
                    {"type", lightType},
                    {"color", ToJson(object.light.color)},
                    {"intensity", object.light.intensity},
                    {"range", object.light.range},
                    {"innerConeAngle", object.light.innerConeAngle},
                    {"outerConeAngle", object.light.outerConeAngle}
                };
            }
            if (object.hasRigidBody) {
                components["rigidBody"] = {
                    {"enabled", object.rigidBody.enabled},
                    {"kinematic", object.rigidBody.kinematic},
                    {"useGravity", object.rigidBody.useGravity},
                    {"mass", object.rigidBody.mass},
                    {"linearDamping", object.rigidBody.linearDamping},
                    {"angularDamping", object.rigidBody.angularDamping}
                };
            }
            if (object.hasCollider) {
                const char* shape = object.collider.shape == ColliderShape::Sphere ? "Sphere" :
                    object.collider.shape == ColliderShape::Capsule ? "Capsule" : "Box";
                components["collider"] = {
                    {"enabled", object.collider.enabled},
                    {"shape", shape},
                    {"center", ToJson(object.collider.center)},
                    {"size", ToJson(object.collider.size)},
                    {"radius", object.collider.radius},
                    {"height", object.collider.height},
                    {"isTrigger", object.collider.isTrigger}
                };
            }
            if (object.hasScript) {
                components["script"] = {
                    {"enabled", object.script.enabled},
                    {"sourcePath", object.script.sourcePath},
                    {"source", object.script.source}
                };
            }
            // Health component (stored within ScriptComponent)
            Json healthJson;
            if (object.hasHealth) {
                healthJson = {
                    {"enabled", object.health.enabled},
                    {"health", object.health.health}
                };
            } else {
                healthJson = {{"enabled", true}, {"health", 100.0f}};
            }
            document["objects"].push_back({
                {"id", object.id},
                {"name", object.name},
                {"type", ObjectTypeName(object.type)},
                {"active", object.active},
                {"visible", object.visible},
                {"layer", object.layer},
                {"transform", {
                    {"position", ToJson(object.transform.position)},
                    {"rotation", ToJson(object.transform.rotation)},
                    {"scale", ToJson(object.transform.scale)}
                }},
                {"components", std::move(components)},
                {"health", std::move(healthJson)}
            });
        }

        const std::filesystem::path parent = path.parent_path();
        if (!parent.empty()) {
            std::filesystem::create_directories(parent);
        }
        std::ofstream output(path, std::ios::binary | std::ios::trunc);
        if (!output) {
            error = "Could not open the scene file for writing: " + path.string();
            return false;
        }
        output << document.dump(2) << '\n';
        if (!output) {
            error = "Could not write the scene file: " + path.string();
            return false;
        }
        error.clear();
        return true;
    } catch (const std::exception& exception) {
        error = exception.what();
        return false;
    }
}

bool SceneSerializer::Load(const std::filesystem::path& path, Scene& scene, std::string& error) {
    // Parse and validate a temporary Scene. Only after every object and component
    // has passed validation is it moved into the caller-owned Scene.
    try {
        std::ifstream input(path, std::ios::binary);
        if (!input) {
            error = "Could not open the scene file: " + path.string();
            return false;
        }

        const Json document = Json::parse(input);
        if (!document.is_object() || !document.contains("version") ||
            !document["version"].is_number_integer() ||
            (document["version"].get<int>() < 1 || document["version"].get<int>() > 3) ||
            !document.contains("name") || !document["name"].is_string() ||
            !document.contains("objects") || !document["objects"].is_array()) {
            error = "The file is not a supported scene document (expected version 1, 2, or 3).";
            return false;
        }

        Scene loaded(document["name"].get<std::string>());
        std::unordered_set<std::uint64_t> ids;
        for (const Json& value : document["objects"]) {
            GameObject object;
            if (!ReadObject(value, object) || object.id == 0 || !ids.insert(object.id).second ||
                !loaded.AddObject(std::move(object))) {
                error = "The scene contains an invalid object or duplicate object ID.";
                return false;
            }
        }

        scene = std::move(loaded);
        error.clear();
        return true;
    } catch (const Json::parse_error& exception) {
        error = std::string("Invalid scene JSON: ") + exception.what();
        return false;
    } catch (const Json::exception& exception) {
        error = std::string("Invalid scene data: ") + exception.what();
        return false;
    } catch (const std::exception& exception) {
        error = exception.what();
        return false;
    }
}

}
