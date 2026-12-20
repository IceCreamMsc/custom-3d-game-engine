# Requirements

## Build requirements

| Requirement | Source-verified value |
|---|---|
| Language standard | C++20 |
| CMake | 3.20 or newer |
| Windows shell | MSYS2 MinGW64 documented |
| Build generator | Ninja |
| Debugger | GDB |
| Lua | 5.4.8, fetched by CMake |

The `CMakeLists.txt` supports either MSVC or MinGW for source compilation. The
repository's VS Code tasks use the MSYS2 MinGW toolchain.

## Runtime requirements

- Windows desktop.
- A working graphics context supported by Raylib.
- The repository asset folders available relative to the current working directory.
- The executable can use static MinGW runtime libraries when linked with `-static`.

## Not required

- No Lua interpreter is required at runtime; Lua is linked as a static library.
- No external physics package is required.
- No Python runtime is required.
