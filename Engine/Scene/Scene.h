#pragma once

#include "raylib.h"

#include <cstdint>
#include <string>
#include <vector>

namespace Engine {

/// @brief Primitive/object kinds that can be displayed and serialized.
enum class ObjectType {
    Empty,
    Cube,
    Sphere,
    Plane,
    DirectionalLight,
    PointLight,
    SpotLight,
    Camera
};

/// @brief Supported light component kinds.
enum class LightType {
    Directional,
    Point,
    Spot
};

/// @brief Shapes supported by the collider component.
enum class ColliderShape {
    Box,
    Sphere,
    Capsule
};

/// @brief World-space position, Euler rotation, and per-axis scale.
struct Transform {
    Vector3 position{0.0f, 0.0f, 0.0f};
    Vector3 rotation{0.0f, 0.0f, 0.0f};
    Vector3 scale{1.0f, 1.0f, 1.0f};
};

/// @brief Visual primitive settings attached to a GameObject.
struct MeshRendererComponent {
    bool enabled = true;
    Color tint{120, 155, 190, 255};
    bool castShadows = true;
    bool receiveShadows = true;
};

/// @brief Scene-camera settings. These are data, not the active viewport camera.
struct CameraComponent {
    bool enabled = true;
    bool primary = false;
    float fieldOfView = 60.0f;
    float nearClip = 0.1f;
    float farClip = 1000.0f;
};

/// @brief Light data and guide settings.
struct LightComponent {
    bool enabled = true;
    LightType type = LightType::Point;
    Color color{255, 244, 220, 255};
    float intensity = 1.0f;
    float range = 10.0f;
    float innerConeAngle = 20.0f;
    float outerConeAngle = 35.0f;
};

/// @brief Rigid-body data. Current engine builds do not run a physics solver.
struct RigidBodyComponent {
    bool enabled = true;
    bool kinematic = false;
    bool useGravity = true;
    float mass = 1.0f;
    float linearDamping = 0.01f;
    float angularDamping = 0.05f;
};

/// @brief Collider shape data and trigger state.
struct ColliderComponent {
    bool enabled = true;
    ColliderShape shape = ColliderShape::Box;
    Vector3 center{0.0f, 0.0f, 0.0f};
    Vector3 size{1.0f, 1.0f, 1.0f};
    float radius = 0.5f;
    float height = 2.0f;
    bool isTrigger = false;
    float friction = 0.5f;
    float bounciness = 0.0f;
};

/// @brief Lua source and file-backed script attachment.
struct ScriptComponent {
    bool enabled = true;
    std::string sourcePath;
    std::string source =
        "function update(dt)\n"
        "    -- Example: game.translate(dt, 0, 0)\n"
        "end\n";
    /// @brief Health value when the object has a health component.
    /// Clamped to [0, 100] range; 0 means dead/disabled.
    float health = 100.0f;
};

/// @brief A scene entity that stores direct component fields instead of virtual components.
struct GameObject {
    std::uint64_t id = 0;
    std::string name;
    ObjectType type = ObjectType::Empty;
    Transform transform;
    bool hasMeshRenderer = false;
    MeshRendererComponent meshRenderer;
    bool hasCamera = false;
    CameraComponent camera;
    bool hasLight = false;
    LightComponent light;
    bool hasRigidBody = false;
    RigidBodyComponent rigidBody;
    bool hasCollider = false;
    ColliderComponent collider;
    bool hasScript = false;
    ScriptComponent script;
    bool hasHealth = false;
    int layer = 0;
    bool active = true;
    bool visible = true;
};

/// @brief Owns GameObjects and provides creation, lookup, and removal operations.
class Scene {
public:
    explicit Scene(std::string name = "Untitled");

    const std::string& GetName() const;
    void SetName(std::string name);

    const std::vector<GameObject>& GetObjects() const;

    GameObject& CreateObject(ObjectType type, std::string name);
    bool AddObject(GameObject object);
    bool RemoveObject(std::uint64_t id);
    GameObject* FindObject(std::uint64_t id);
    const GameObject* FindObject(std::uint64_t id) const;

    /// @brief Get the object with the primary camera, if any.
    /// @return GameObject with CameraComponent.primary == true, or nullptr.
    GameObject* GetPrimaryCameraObject();

    /// @brief Get the primary camera component settings.
    /// @return CameraComponent if a primary camera exists, otherwise default.
    CameraComponent GetPrimaryCameraComponent() const;

private:
    std::string m_name;
    std::vector<GameObject> m_objects;
    std::uint64_t m_nextId = 1;
};

const char* ObjectTypeName(ObjectType type);
bool ParseObjectType(const std::string& name, ObjectType& type);

}
