# Engine Status

## Current Development Stage: **Pre-Alpha (Prototype)**

### Engine Core
- ✅ Core loop running with Raylib + ImGui integration
- ✅ Window management and OS input handling
- ✅ Basic rendering pipeline (triangles, cameras, lights)
- ✅ Scene graph with GameObject/Transform system
- ✅ Component-based architecture (MeshRenderer, Camera, Light, RigidBody, Collider, Script)

### Scripting & Logic
- ✅ Lua runtime integration with `ScriptRuntime`
- ✅ Basic API: position, rotation, scale, health, visibility, enabled/disabled
- ✅ Key event callbacks (KeyDown, KeyPressed, KeyReleased)
- ✅ Object manipulation from Lua (Get/Set properties, Translate/Rotate/Scale)

### Rendering Features
- ✅ MeshRenderer component with tint and shadow support
- ✅ CameraComponent with FOV and clip planes
- ✅ LightComponent (Directional, Point, Spot) with intensity and range
- ✅ Basic shapes: Cube, Sphere, Plane
- ✅ ImGui editor overlay for scene manipulation

### Physics
- ⚠️ **RigidBody data defined but no physics solver integrated** — Components store mass, damping, gravity settings but the engine does not yet run a physics simulation step.

### Assets & Pipeline
- ✅ Lua script source files embeddable on GameObjects
- ✅ Scene serialization/deserialization (JSON-based)
- ⚠️ No asset import pipeline (models, animations, textures) beyond built-in primitives
- ⚠️ No material system beyond built-in tint colors

### Editor UI
- ✅ Lua code editor (CodeEditor) with syntax highlighting
- ✅ Script workspace management
- ✅ Editor preferences and theming
- ⚠️ No model/animation/terrain editors yet
- ⚠️ No prefab system or asset browser

### Target Platforms
- ✅ Windows (Desktop GL) — Build and run confirmed
- ⚠️ Linux — CMake configured, untested
- ⚠️ macOS — CMake configured, untested
- ⚠️ WebGL — Dependency fetching configured, not yet built/targeted
- ⚠️ Mobile (iOS/Android) — Backend dependencies available (raylib/glfw), not yet targeted

### Roadmap Milestones
| Milestone | Target | Description |
|-----------|--------|-------------|
| **MVP Feature Set** | Q2 2025 | Core gameplay loops, basic rendering, Lua scripting, scene editing |
| **Alpha Release** | Q3 2025 | PBR materials, animation system, audio engine, physics integration |
| **Beta Release** | Q1 2026 | ECS migration, NavMesh AI, full content pipeline, platform ports |
| **Release Candidate** | Q3 2026 | Console targeting, VR/AR, build pipeline, packaging |
| **1.0 Release** | 2027+ | Full AAA feature set, documented API, stability & performance targets |