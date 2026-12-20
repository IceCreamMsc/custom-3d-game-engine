# Developer guide

The engine is a C++20 executable with a single application frame loop. Most
editor behavior currently lives in `Application::Run`; components are explicit
data structures rather than registered component instances.

## Core rules

- Add scene state to `GameObject` and copy paths.
- Add Inspector controls and set `sceneDirty`.
- Add JSON save/load validation.
- Add Lua bindings explicitly to `RegisterApi`.
- Add completion/API metadata for discoverability.
- Add tests for serialization and runtime behavior.

## Extension diagrams

```mermaid
flowchart LR
    A[Scene data] --> B[Inspector]
    A --> C[Serializer]
    A --> D[Renderer]
    E[Lua binding] --> F[ScriptRuntime]
    F --> A
```
