#pragma once

#include "Engine/Scene/Scene.h"
#include "raymath.h"

#include <algorithm>
#include <cmath>

namespace Engine {

struct GizmoAxis {
    Vector3 direction;
    float offset;
};

inline Vector3 WorldAxis(int axis) {
    if (axis == 0) return {1.0f, 0.0f, 0.0f};
    if (axis == 1) return {0.0f, 1.0f, 0.0f};
    return {0.0f, 0.0f, 1.0f};
}

inline float SnapDrag(float& pending, float delta, float step) {
    pending += delta;
    const float snapped = std::round(pending / step) * step;
    pending -= snapped;
    return snapped;
}

inline Vector3 LocalHalfExtents(const GameObject& object) {
    if (object.type == ObjectType::Empty) return {0.0f, 0.0f, 0.0f};
    const Vector3 scale = object.transform.scale;
    return {
        0.5f * std::fabs(scale.x),
        object.type == ObjectType::Plane ? 0.0f : 0.5f * std::fabs(scale.y),
        0.5f * std::fabs(scale.z)
    };
}

inline Matrix ObjectRotation(const GameObject& object) {
    const Vector3 rotation = object.transform.rotation;
    return MatrixMultiply(
        MatrixMultiply(MatrixRotateZ(rotation.z * DEG2RAD), MatrixRotateX(rotation.x * DEG2RAD)),
        MatrixRotateY(rotation.y * DEG2RAD));
}

inline GizmoAxis GetGizmoAxis(const GameObject& object, bool localAxes, int axis) {
    const Vector3 half = LocalHalfExtents(object);
    const Matrix rotation = ObjectRotation(object);
    if (localAxes) {
        const float halves[] = {half.x, half.y, half.z};
        return {Vector3Transform(WorldAxis(axis), rotation), halves[axis]};
    }

    const Vector3 sides[] = {
        Vector3Transform({half.x, 0.0f, 0.0f}, rotation),
        Vector3Transform({0.0f, half.y, 0.0f}, rotation),
        Vector3Transform({0.0f, 0.0f, half.z}, rotation)
    };
    float sum = 0.0f;
    float squares = 0.0f;
    for (const Vector3& side : sides) {
        const float along = std::fabs(Vector3DotProduct(side, WorldAxis(axis)));
        sum += along;
        squares += along * along;
    }
    return {WorldAxis(axis), object.type == ObjectType::Sphere ? std::sqrt(squares) : sum};
}

inline float GizmoRingRadius(const GameObject& object, float size) {
    const Vector3 half = LocalHalfExtents(object);
    const float reach = object.type == ObjectType::Sphere
        ? std::max({half.x, half.y, half.z})
        : Vector3Length(half);
    return reach > 0.0f ? std::max(size, reach + size * 0.2f) : size;
}

}
