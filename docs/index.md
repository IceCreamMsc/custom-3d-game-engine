---
layout: home

hero:
  name: Custom 3D Game Engine
  text: Build, edit, and script your scenes
  tagline: A C++20 desktop engine editor with Raylib rendering, Lua 5.4 gameplay scripting, and an integrated ImGui workspace.
  actions:
    - theme: brand
      text: Get started
      link: /getting-started/
    - theme: alt
      text: Lua scripting
      link: /scripting/
    - theme: alt
      text: API reference
      link: /api/

features:
  - title: Scene editing
    details: Create primitives, organize objects, edit transforms, pick objects in the viewport, and attach components.
  - title: Lua gameplay
    details: Use start and update callbacks, transform the attached object, and query keyboard input.
  - title: Integrated editor
    details: Switch between Scene and Lua Script tabs, browse project files, inspect objects, and save layouts.
  - title: Verified serialization
    details: Save versioned JSON scenes with components and embedded or file-backed Lua sources.
  - title: C++ extension points
    details: Extend scene structures, Inspector UI, renderer code, systems, and Lua bindings directly.
  - title: Source-accurate status
    details: Current limitations are identified instead of presenting planned systems as working features.
---

## Start in minutes

1. [Install the Windows toolchain](/getting-started/installation).
2. [Configure and build](/getting-started/building).
3. [Create your first scene](/getting-started/first-scene).
4. Attach a Lua script and press **Play**.

## Choose a learning path

### New to the engine

1. [Editor overview](/editor/)
2. [Scene workflow](/editor/scene-workflow)
3. [Lua basics](/scripting/lua-basics)
4. [Lifecycle and execution](/scripting/lifecycle)

### Extending the engine

1. [Architecture](/engine/)
2. [Project structure](/development/project-structure)
3. [Add components](/development/adding-components)
4. [Adding Lua bindings](/scripting/extending-lua-api)

## Current status

The engine supports scene editing, a Raylib viewport, component data, JSON
serialization, Lua scripts, and Play/Pause/Stop. It does not include active
physics, applied material lighting/shadows, scene-camera rendering, audio,
undo/redo, or runtime packaging.
