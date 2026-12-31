#include "Engine/Scene/Scene.h"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

namespace Engine {

/// Constructs an empty scene. Object IDs are allocated separately and start at 1.
Scene::Scene(std::string name)
    : m_name(std::move(name)) {}

const std::string& Scene::GetName() const {
    return m_name;
}

void Scene::SetName(std::string name) {
    m_name = std::move(name);
}

const std::vector<GameObject>& Scene::GetObjects() const {
    return m_objects;
}

GameObject& Scene::CreateObject(ObjectType type, std::string name) {
    // IDs are monotonically allocated and are never reused in this Scene instance.
    if (m_nextId == 0 || m_nextId == std::numeric_limits<std::uint64_t>::max()) {
        throw std::overflow_error("The scene has exhausted its available object IDs.");
    }

    GameObject object;
    object.id = m_nextId++;
    object.name = std::move(name);
    object.type = type;
    object.hasMeshRenderer = type != ObjectType::Empty;
    m_objects.push_back(std::move(object));
    return m_objects.back();
}

bool Scene::AddObject(GameObject object) {
    if (object.id == 0 || FindObject(object.id) != nullptr ||
        object.id == std::numeric_limits<std::uint64_t>::max()) {
        return false;
    }

    if (object.id >= m_nextId) {
        m_nextId = object.id + 1;
    }
    m_objects.push_back(std::move(object));
    return true;
}

bool Scene::RemoveObject(std::uint64_t id) {
    // GameObjects are stored in a vector, so removal may invalidate external pointers.
    const auto object = std::find_if(m_objects.begin(), m_objects.end(),
        [id](const GameObject& candidate) { return candidate.id == id; });
    if (object == m_objects.end()) {
        return false;
    }

    m_objects.erase(object);
    return true;
}

GameObject* Scene::FindObject(std::uint64_t id) {
    const auto object = std::find_if(m_objects.begin(), m_objects.end(),
        [id](const GameObject& candidate) { return candidate.id == id; });
    return object == m_objects.end() ? nullptr : &*object;
}

const GameObject* Scene::FindObject(std::uint64_t id) const {
    const auto object = std::find_if(m_objects.begin(), m_objects.end(),
        [id](const GameObject& candidate) { return candidate.id == id; });
    return object == m_objects.end() ? nullptr : &*object;
}

const char* ObjectTypeName(ObjectType type) {
    switch (type) {
    case ObjectType::Empty: return "Empty";
    case ObjectType::Cube: return "Cube";
    case ObjectType::Sphere: return "Sphere";
    case ObjectType::Plane: return "Plane";
    case ObjectType::DirectionalLight: return "DirectionalLight";
    case ObjectType::PointLight: return "PointLight";
    case ObjectType::SpotLight: return "SpotLight";
    case ObjectType::Camera: return "Camera";
    }
    return "Empty";
}

GameObject* Scene::GetPrimaryCameraObject() {
    for (auto& object : m_objects) {
        if (object.hasCamera && object.camera.primary) {
            return &object;
        }
    }
    return nullptr;
}

CameraComponent Scene::GetPrimaryCameraComponent() const {
    for (const auto& object : m_objects) {
        if (object.hasCamera && object.camera.primary) {
            return object.camera;
        }
    }
    // Return default camera component
    return CameraComponent{true, false, 60.0f, 0.1f, 1000.0f};
}

bool ParseObjectType(const std::string& name, ObjectType& type) {
    if (name == "Empty") type = ObjectType::Empty;
    else if (name == "Cube") type = ObjectType::Cube;
    else if (name == "Sphere") type = ObjectType::Sphere;
    else if (name == "Plane") type = ObjectType::Plane;
    else if (name == "DirectionalLight") type = ObjectType::DirectionalLight;
    else if (name == "PointLight") type = ObjectType::PointLight;
    else if (name == "SpotLight") type = ObjectType::SpotLight;
    else if (name == "Camera") type = ObjectType::Camera;
    else return false;
    return true;
}

}
