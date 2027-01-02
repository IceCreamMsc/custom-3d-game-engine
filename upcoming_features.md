# Upcoming Features

## Graphical & Rendering upgrades

- **Physically Based Rendering (PBR)** — Albedo, metalness, roughness, normal maps with physically accurate lighting responses.
- **HDR Rendering** — High dynamic range framebuffer, tone mapping (Reinhard, ACES), and bloom post-process.
- **Screen-Space Effects** — SSAO, depth of field, motion blur, and color grading pipeline.
- **Physically Based Shadows** — PCF + Variance Shadow Maps for directional/point/spot lights.
- **Physically Based Water/Reflections** — Planar reflection + screen-space refraction with flow mapping.

## Animation & Physics

- **Animation System** — Skeletal animation with skinned meshes, hierarchy, and pose blending.
- **Animation State Machine** — Finite state machine or blend tree for walk/run/jump/idle transitions.
- **Rigid Body Physics Engine** — Full integration with a physics library (e.g., PhysX, Bullet, or Box2D for 2D) for collision detection, forces, and rigid body motion.
- **Soft Body Support** — Basic soft body deformation for cloth, flags, and organic objects.
- **Collision Detection Pipeline** — BVH/SAH acceleration structures for broad-phase and narrow-phase queries.

## Audio

- **Audio Engine** — 3D audio with positional attenuation, reocclusion, and listener orientation.
- **Audio Effects** — Reverb send, EQ, compression, and real-time effects bus routing.
- **Streaming Audio** — OGG/WEBM streaming for large sound effects and music tracks.
- **Music Manager** — Playlist support, crossfade, and dynamic track switching.

## Content Pipeline & Tools

- **Material Editor** — Graph-based shader graph for authoring PBR materials visually.
- **Terrain System** — Heightmap generation, LOD (geomipmaps/ROAM), and detail texturing.
- **Animation Importer** — glTF/Assimp pipeline for importing models with animations, skins, and morph targets.
- **Prefab System** — Scene snapshots that can be instantiated and overridden at runtime.
- **Versioned Asset Database** — CRC-based asset fingerprinting and dependency tracking.

## Gameplay Systems

- **Entity Component System (ECS)** — Data-oriented architecture replacing the current GameObject composition for performance.
- **NavMesh Navigation** — Dynamic obstacle handling and pathfinding for AI agents.
- **Behavior Tree AI** — Hierarchical task network AI system for complex agent decision-making.
- **Dialogue System** — Node-based or tree-based NPC conversation framework.
- **Day/Night Cycle** — Sun position animation, skybox transitions, and atmospheric scattering.

## Engine Infrastructure

- **Job System** — Thread-safe parallel processing for systems that scale across cores.
- **Job-Based Workers** — Work stealing or fixed-pool workers for task distribution.
- **Serialization Overhaul** — Binary serialization with schema evolution, optional fields, and plug-in extensibility.
- **Resource Management** — Async loading, reference counting, and lazy initialization.
- **Scripting API Expansion** — Additional Lua/C++ bindings for physics, audio, animation, and UI.
- **Build Pipeline** — Cross-platform project files (VSCode, Xcode, Android NDK, WebGL) and automated CI builds.

## Platform & Distribution

- **Console Targeting** — Licensed SDK integration for PlayStation, Xbox, and Nintendo Switch.
- **WebGPU Renderer** — Next-generation GPU API support via WebGPU for browser deployment.
- **Mobile Optimizations** — ARM64 builds, touch input, and battery-conscious rendering paths.
- **VR/AR Support** — OpenXR integration for immersive headset experiences.
- **Packaging & Installer** — One-click installers, signed binaries, and auto-update frameworks.