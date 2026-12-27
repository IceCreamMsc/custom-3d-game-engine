#include "Engine/Core/GizmoMath.h"

#include <cmath>
#include <iostream>

namespace {

bool Near(float actual, float expected, const char* message) {
    if (std::fabs(actual - expected) < 0.001f) return true;
    std::cerr << message << ": expected " << expected << ", got " << actual << '\n';
    return false;
}

}

int main() {
    Engine::GameObject cube;
    cube.type = Engine::ObjectType::Cube;
    bool passed = true;

    passed &= Near(Engine::GetGizmoAxis(cube, false, 0).offset, 0.5f, "unit cube X offset");

    cube.transform.scale = {8.0f, 2.0f, 1.0f};
    passed &= Near(Engine::GetGizmoAxis(cube, false, 0).offset, 4.0f, "scaled cube X offset");
    passed &= Near(Engine::GetGizmoAxis(cube, false, 1).offset, 1.0f, "scaled cube Y offset");

    cube.transform.rotation = {0.0f, 90.0f, 0.0f};
    passed &= Near(Engine::GetGizmoAxis(cube, false, 0).offset, 0.5f, "rotated cube world X offset");
    passed &= Near(Engine::GetGizmoAxis(cube, false, 2).offset, 4.0f, "rotated cube world Z offset");
    const Engine::GizmoAxis local = Engine::GetGizmoAxis(cube, true, 0);
    passed &= Near(local.offset, 4.0f, "rotated cube local X offset");
    passed &= Near(local.direction.z, -1.0f, "rotated cube local X direction");

    cube.transform.rotation = {0.0f, 0.0f, 0.0f};
    cube.transform.scale = {-6.0f, 1.0f, 1.0f};
    passed &= Near(Engine::GetGizmoAxis(cube, false, 0).offset, 3.0f, "negative scale X offset");

    cube.transform.scale = {4.0f, 4.0f, 4.0f};
    if (Engine::GizmoRingRadius(cube, 1.0f) <= std::sqrt(12.0f)) {
        std::cerr << "rotate ring is inside the scaled cube\n";
        passed = false;
    }

    Engine::GameObject plane;
    plane.type = Engine::ObjectType::Plane;
    plane.transform.scale = {6.0f, 3.0f, 2.0f};
    passed &= Near(Engine::GetGizmoAxis(plane, false, 0).offset, 3.0f, "plane X offset");
    passed &= Near(Engine::GetGizmoAxis(plane, false, 1).offset, 0.0f, "plane Y offset");

    Engine::GameObject sphere;
    sphere.type = Engine::ObjectType::Sphere;
    sphere.transform.scale = {2.0f, 2.0f, 2.0f};
    sphere.transform.rotation = {0.0f, 45.0f, 0.0f};
    passed &= Near(Engine::GetGizmoAxis(sphere, false, 0).offset, 1.0f, "rotated sphere X offset");

    Engine::GameObject empty;
    empty.transform.scale = {5.0f, 5.0f, 5.0f};
    passed &= Near(Engine::GetGizmoAxis(empty, false, 0).offset, 0.0f, "empty X offset");
    passed &= Near(Engine::GizmoRingRadius(empty, 1.0f), 1.0f, "empty ring radius");

    float pending = 0.0f;
    float moved = 0.0f;
    for (int frame = 0; frame < 100; ++frame) moved += Engine::SnapDrag(pending, 0.03f, 1.0f);
    passed &= Near(moved, 3.0f, "slow drag with grid snap");
    for (int frame = 0; frame < 100; ++frame) moved += Engine::SnapDrag(pending, -0.03f, 1.0f);
    passed &= Near(moved, 0.0f, "slow drag back with grid snap");

    pending = 0.0f;
    float turned = 0.0f;
    for (int frame = 0; frame < 40; ++frame) turned += Engine::SnapDrag(pending, 1.0f, 15.0f);
    passed &= Near(turned, 45.0f, "slow drag with angle snap");

    return passed ? 0 : 1;
}
