cmake_minimum_required(VERSION 3.20)
project(GameEngine VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# Pin third-party libraries to specific tags for reproducible builds
# Fix: CMP0169 policy must be set BEFORE FetchContent_Declare for it to take effect
cmake_policy(SET CMP0169 OLD)

# Pin third-party libraries to specific tags for reproducible builds
FetchContent_Declare(raylib GIT_REPOSITORY https://github.com/raysan5/raylib.git GIT_TAG 5.5)
FetchContent_Declare(imgui GIT_REPOSITORY https://github.com/ocornut/imgui.git GIT_TAG v1.90.4)
# rlImGui 2023.10 is not a published ref. Pin the last revision that still
# targets the public ImGui API shipped by v1.90.4 (newer revisions use
# ImGui::GetPlatformIO(), which is not available in that release).
FetchContent_Declare(rlimgui GIT_REPOSITORY https://github.com/raylib-extras/rlImGui.git GIT_TAG 61008c09bbb104f0af2c1f2c90ebedf52a87fa30)
FetchContent_Declare(imgui_color_text_edit
    GIT_REPOSITORY https://github.com/BalazsJako/ImGuiColorTextEdit.git
    # The latest revision targets ImGui 1.92 (PushItemFlag/PopItemFlag).
    # This revision builds against ImGui 1.90.4.
    GIT_TAG 0a88824f7de8d0bd11d8419066caa7d3469395c4
)
FetchContent_Declare(nlohmann_json GIT_REPOSITORY https://github.com/nlohmann/json.git GIT_TAG v3.11.3)
# Use Lua 5.4.8 source directly via URL
FetchContent_Declare(lua
    URL https://www.lua.org/ftp/lua-5.4.8.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(raylib imgui rlimgui nlohmann_json)
if(POLICY CMP0169)
    cmake_policy(SET CMP0169 OLD)
endif()
FetchContent_GetProperties(lua)
if(NOT lua_POPULATED)
    FetchContent_Populate(lua)
endif()
FetchContent_GetProperties(imgui_color_text_edit)
if(NOT imgui_color_text_edit_POPULATED)
    FetchContent_Populate(imgui_color_text_edit)
endif()

file(GLOB LUA_SOURCES CONFIGURE_DEPENDS "${lua_SOURCE_DIR}/src/*.c")
list(FILTER LUA_SOURCES EXCLUDE REGEX "/(lua|luac)\\.c$")
add_library(lua STATIC ${LUA_SOURCES})
target_include_directories(lua PUBLIC "${lua_SOURCE_DIR}/src")
if(WIN32)
    target_compile_definitions(lua PRIVATE LUA_USE_WINDOWS)
endif()

add_library(imgui STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
)
target_include_directories(imgui PUBLIC ${imgui_SOURCE_DIR})
if(MSVC)
    target_compile_options(imgui PRIVATE /W0)
else()
    target_compile_options(imgui PRIVATE -w)
endif()

add_library(rlimgui STATIC
    ${rlimgui_SOURCE_DIR}/rlImGui.cpp
)
target_include_directories(rlimgui PUBLIC ${rlimgui_SOURCE_DIR} ${imgui_SOURCE_DIR})
target_link_libraries(rlimgui PUBLIC raylib imgui)

add_library(imgui_color_text_edit STATIC
    ${imgui_color_text_edit_SOURCE_DIR}/TextEditor.cpp
)
target_include_directories(imgui_color_text_edit PUBLIC ${imgui_color_text_edit_SOURCE_DIR})
target_link_libraries(imgui_color_text_edit PUBLIC imgui)
if(MSVC)
    target_compile_options(imgui_color_text_edit PRIVATE /W0)
else()
    target_compile_options(imgui_color_text_edit PRIVATE -w)
endif()

# Deliberate source list - Engine modules only, excluding known problematic/incompatible files
file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS
    "Engine/Core/*.cpp"
    "Engine/Scene/*.cpp"
    "Engine/Serialization/*.cpp"
    "Engine/EditorUI/IconManager.cpp"
    "Engine/EditorUI/EditorTheme.cpp"
    "Engine/EditorUI/EditorPreferences.cpp"
    "Engine/EditorUI/LuaCodeEditor.cpp"
    "Engine/EditorUI/LuaScriptWorkspace.cpp"
    "Engine/Scripting/ScriptRuntime.cpp"
)
# Explicitly exclude the incompatible EditorUI.cpp implementation
list(FILTER ENGINE_SOURCES EXCLUDE REGEX "/Engine/EditorUI/EditorUI\\.cpp$")

# Launcher source
file(GLOB_RECURSE LAUNCHER_SOURCES
    "Source/Launcher.cpp"
    "Source/Launcher.h"
)

add_executable(GameEngineLauncher
    Source/main.cpp
    ${ENGINE_SOURCES}
    ${LAUNCHER_SOURCES}
)

target_include_directories(GameEngineLauncher PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${raylib_SOURCE_DIR}/src
    ${rlimgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}
    ${imgui_color_text_edit_SOURCE_DIR}
    ${lua_SOURCE_DIR}/src
)

target_link_libraries(GameEngineLauncher PRIVATE raylib rlimgui imgui_color_text_edit nlohmann_json::nlohmann_json lua)

if(MINGW)
    target_link_options(GameEngineLauncher PRIVATE -static)
endif()

if(MSVC)
    target_compile_options(GameEngineLauncher PRIVATE /W4 /permissive-)
else()
    target_compile_options(GameEngineLauncher PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Set output directory for launcher exe (same as GameEngine)
set_target_properties(GameEngineLauncher PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/Builds"
)

# Original GameEngine executable
add_executable(GameEngine
    ${ENGINE_SOURCES}
)

target_include_directories(GameEngine PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${raylib_SOURCE_DIR}/src
    ${rlimgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}
    ${imgui_color_text_edit_SOURCE_DIR}
    ${lua_SOURCE_DIR}/src
)

target_link_libraries(GameEngine PRIVATE raylib rlimgui imgui_color_text_edit nlohmann_json::nlohmann_json lua)

if(MINGW)
    target_link_options(GameEngine PRIVATE -static)
endif()

if(MSVC)
    target_compile_options(GameEngine PRIVATE /W4 /permissive-)
else()
    target_compile_options(GameEngine PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(SceneSerializerTests
        Tests/SceneSerializerTests.cpp
        Engine/Scene/Scene.cpp
        Engine/Serialization/SceneSerializer.cpp
        Engine/Scripting/ScriptRuntime.cpp
    )
    target_include_directories(SceneSerializerTests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${raylib_SOURCE_DIR}/src
        ${nlohmann_json_SOURCE_DIR}/include
        ${lua_SOURCE_DIR}/src
    )
    target_link_libraries(SceneSerializerTests PRIVATE lua)
    add_test(NAME SceneSerializerTests COMMAND SceneSerializerTests)

    add_executable(GizmoMathTests
        Tests/GizmoMathTests.cpp
    )
    target_include_directories(GizmoMathTests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${raylib_SOURCE_DIR}/src
    )
    add_test(NAME GizmoMathTests COMMAND GizmoMathTests)

    add_executable(EditorPreferencesTests
        Tests/EditorPreferencesTests.cpp
        Engine/EditorUI/EditorPreferences.cpp
    )
    target_include_directories(EditorPreferencesTests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${nlohmann_json_SOURCE_DIR}/include
    )
    add_test(NAME EditorPreferencesTests COMMAND EditorPreferencesTests)

    add_executable(LuaScriptWorkspaceTests
        Tests/LuaScriptWorkspaceTests.cpp
        Engine/EditorUI/LuaCodeEditor.cpp
        Engine/EditorUI/LuaScriptWorkspace.cpp
    )
    target_include_directories(LuaScriptWorkspaceTests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${imgui_color_text_edit_SOURCE_DIR}
        ${imgui_SOURCE_DIR}
    )
    target_link_libraries(LuaScriptWorkspaceTests PRIVATE imgui_color_text_edit imgui)
    add_test(NAME LuaScriptWorkspaceTests COMMAND LuaScriptWorkspaceTests)
endif()

set_target_properties(GameEngine PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/Builds"
)
