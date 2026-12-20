# Adding an Engine System

There is no service locator or system registry. New systems can follow a direct
application-owned pattern.

## Example pattern

```cpp
class PhysicsSystem {
public:
    void Update(Scene& scene, float deltaTime);
};
```

Ownership can be added to `Application`:

```cpp
// Application.h
PhysicsSystem m_physicsSystem;
```

Update it from `Application::Run`:

```cpp
if (isPlaying && !isPaused) {
    m_physicsSystem.Update(m_scene, std::min(GetFrameTime(), 0.1f));
}
```

This example is architectural guidance, not existing engine behavior.
