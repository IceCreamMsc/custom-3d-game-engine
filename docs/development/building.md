# Development Building

See [Getting Started: Building](../getting-started/building.md) for the normal
MinGW workflow.

## Executable output

CMake sets `GameEngine` RUNTIME_OUTPUT_DIRECTORY to `Builds`.

## Dependency model

Most dependencies use CMake FetchContent. Lua and ImGuiColorTextEdit are populated
and compiled as static libraries.

## MinGW linking

When `MINGW` is detected, the executable target receives `-static`.
