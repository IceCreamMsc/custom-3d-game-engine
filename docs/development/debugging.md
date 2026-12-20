# Development Debugging

## VS Code

The launch configuration uses GDB:

- Program: `Builds/GameEngine.exe`
- CWD: workspace root
- Pre-launch task: Build Engine

## C++ logging

No general engine debugger is implemented. Use status, Console, Output Log,
or `std::cerr` only in test executables.

## Lua debugging

Use `print`, syntax Check, the Lua diagnostics line marker, and runtime error text.
