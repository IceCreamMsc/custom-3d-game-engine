# Coding Conventions

## Language

- C++20.
- C++ extensions disabled in CMake.
- MinGW and MSVC warning behavior differ; source builds with warnings enabled.

## Style visible in source

- 4-space indentation.
- `PascalCase` for types and public methods.
- `camelCase` for local variables and private fields are prefixed with `m_`.
- `UpperCamelCase` enum values.
- Header guards with `#pragma once`.
- Namespaces follow subsystem boundaries.
- Errors are returned through `std::string& error` by many services.

## Memory

Prefer `std::unique_ptr` for owned Lua documents/runtime states and plain vectors
for scene objects. Avoid storing pointers to vector elements across vector modifications.
