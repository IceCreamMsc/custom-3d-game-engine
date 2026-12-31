cmake_minimum_required(VERSION 3.20)
project(GameEngine VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Fetch third-party dependencies using FetchContent
include(FetchContent)

set(_DEPS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/build/_deps")

# raylib
FetchContent_Declare(raylib
  GIT_REPOSITORY https://github.com/raysan5/raylib.git
  GIT_TAG        5.5
)
math(EXPR raylib_INCLUDE "${CMAKE_CURRENT_BINARY_DIR}/raylib/src")
include(${CMAKE_CURRENT_BINARY_DIR}/raylib/CMakeLists.txt)

# nlohmann_json
FetchContent_Declare(nlohmann_json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG        v3.11.2
)
include(${CMAKE_CURRENT_BINARY_DIR}/nlohmann_json/CMakeLists.txt)

# imgui
FetchContent_Declare(imgui
  GIT_REPOSITORY https://github.com/ocornut/imgui.git
  GIT_TAG        v1.90.3
)
math(EXPR imgui_INCLUDE "${CMAKE_CURRENT_BINARY_DIR}/imgui")
include(${CMAKE_CURRENT_BINARY_DIR}/imgui/CMakeLists.txt)

# rlimgui - manual since not on FetchContent
set(_DEPS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/build/_deps")
set(rlimgui_SRC_DIR "${_DEPS_DIR}/rlimgui")
add_library(rlimgui STATIC
  ${rlimgui_SRC_DIR}/rlImGui.cpp
)
target_include_directories(rlimgui PUBLIC ${rlimgui_SRC_DIR} ${imgui_INCLUDE})
target_link_libraries(rlimgui PUBLIC raylib imgui)

# imgui_color_text_edit - manual since not on FetchContent
set(imgui_ct_SRC_DIR "${_DEPS_DIR}/imgui_color_text_edit")
add_library(imgui_color_text_edit STATIC
    ${imgui_ct_SRC_DIR}/TextEditor.cpp
)
target_include_directories(imgui_color_text_edit PUBLIC ${imgui_ct_SRC_DIR})

# lua - manual since not on FetchContent
set(lua_SRC_DIR "${_DEPS_DIR}/lua/src")
file(GLOB LUA_SOURCES "${lua_SRC_DIR}/*.c" "${lua_SRC_DIR}/*.h")
list(FILTER LUA_SOURCES EXCLUDE "^lua$" EXCLUDE "^luac$" EXCLUDE "^lua\\.h$" EXCLUDE "^luac\\.h$")
add_library(lua STATIC ${LUA_SOURCES})
target_include_directories(lua PUBLIC ${lua_SRC_DIR})
if(WIN32)
    target_compile_definitions(lua PRIVATE LUA_USE_WINDOWS)
endif()

# Engine source files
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

add_executable(GameEngine
    Source/main.cpp
    ${ENGINE_SOURCES}
)

target_include_directories(GameEngine PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${raylib_INCLUDE}
    ${rlimgui_SRC_DIR}
    ${imgui_INCLUDE}
    ${imgui_ct_SRC_DIR}
    ${lua_SRC_DIR}
)
target_link_libraries(GameEngine PRIVATE raylib rlimgui imgui_color_text_edit nlohmann_json::nlohmann_json lua)

set_target_properties(GameEngine PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/Builds"
)