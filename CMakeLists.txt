cmake_minimum_required(VERSION 3.20)
project(GameEngine VERSION 1.0.0 LANGUAGES C CXX)

if(WIN32)
    enable_language(RC)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(raylib GIT_REPOSITORY https://github.com/raysan5/raylib.git GIT_TAG 5.5)
FetchContent_Declare(imgui GIT_REPOSITORY https://github.com/ocornut/imgui.git GIT_TAG 34e18a4b854a19f7fe8bb4e1185d3e332ab0950f)
FetchContent_Declare(rlimgui GIT_REPOSITORY https://github.com/raylib-extras/rlImGui.git GIT_TAG 5c17e70e98ae9f50ca94bdcad0e3b3536b46a203)
FetchContent_Declare(imgui_color_text_edit
    GIT_REPOSITORY https://github.com/BalazsJako/ImGuiColorTextEdit.git
    GIT_TAG ca2f9f1462e3b60e56351bc466acda448c5ea50d
)
FetchContent_Declare(nlohmann_json GIT_REPOSITORY https://github.com/nlohmann/json.git GIT_TAG v3.11.3)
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

file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS
    "Engine/*.cpp"
)
list(FILTER ENGINE_SOURCES EXCLUDE REGEX "/Engine/EditorUI/EditorUI\\.cpp$")

add_executable(GameEngine
    Source/main.cpp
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
    target_compile_options(GameEngine PRIVATE
        $<$<COMPILE_LANGUAGE:CXX>:-Wall -Wextra -Wpedantic>)
endif()

if(WIN32)
    add_executable(GameEngineLauncher WIN32
        Source/Launcher/main.cpp
        Source/Launcher/LauncherApp.cpp
        Source/Launcher/LauncherModel.cpp
        Source/Launcher/LauncherPlatform.cpp
        Source/Launcher/app.rc
        Engine/Scene/Scene.cpp
        Engine/Serialization/SceneSerializer.cpp
        Engine/EditorUI/EditorPreferences.cpp
        Engine/EditorUI/EditorTheme.cpp
    )
    target_include_directories(GameEngineLauncher PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${raylib_SOURCE_DIR}/src
        ${rlimgui_SOURCE_DIR}
        ${imgui_SOURCE_DIR}
        ${nlohmann_json_SOURCE_DIR}/include
    )
    target_compile_definitions(GameEngineLauncher PRIVATE GAME_ENGINE_VERSION="${PROJECT_VERSION}")
    target_link_libraries(GameEngineLauncher PRIVATE raylib rlimgui imgui nlohmann_json::nlohmann_json)
    add_dependencies(GameEngineLauncher GameEngine)
    target_sources(GameEngine PRIVATE Source/Launcher/app.rc)
    if(MINGW)
        target_link_options(GameEngineLauncher PRIVATE -static)
    endif()
    if(MSVC)
        target_compile_options(GameEngineLauncher PRIVATE /W4 /permissive-)
        target_link_options(GameEngineLauncher PRIVATE /ENTRY:mainCRTStartup)
    else()
        target_compile_options(GameEngineLauncher PRIVATE
            $<$<COMPILE_LANGUAGE:CXX>:-Wall -Wextra -Wpedantic>)
    endif()
    set_target_properties(GameEngineLauncher PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/Builds"
    )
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

    add_executable(LauncherModelTests
        Tests/LauncherModelTests.cpp
        Source/Launcher/LauncherModel.cpp
        Engine/Scene/Scene.cpp
        Engine/Serialization/SceneSerializer.cpp
    )
    target_include_directories(LauncherModelTests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${raylib_SOURCE_DIR}/src
        ${nlohmann_json_SOURCE_DIR}/include
    )
    add_test(NAME LauncherModelTests COMMAND LauncherModelTests)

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
        Engine/EditorUI/EditorTheme.cpp
    )
    target_include_directories(EditorPreferencesTests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${nlohmann_json_SOURCE_DIR}/include
        ${imgui_SOURCE_DIR}
    )
    target_link_libraries(EditorPreferencesTests PRIVATE imgui)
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
