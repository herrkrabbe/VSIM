
# ============================================================
# DeepSeek and Claude has worked together and made this CMake.
# It still has some human made code, but AI has touched it so much that this file is considered AI generated

# Engine has only 1 target now
# Cpp and h files are automatically looked for
# Only need to touch CMake now when adding third party stuff, if you do that trough CMake
# ============================================================



cmake_minimum_required(VERSION 3.24)
if (POLICY CMP0168)
    cmake_policy(SET CMP0168 NEW)
endif()
project(Spurv LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(FETCHCONTENT_UPDATES_DISCONNECTED ON)

include(FetchContent)
# Third-party code only: a fresh build folder takes it from the cache instead of compiling it again
find_program(CCACHE_PROGRAM ccache)
if (CCACHE_PROGRAM)
    set(CCACHE_LAUNCHER ${CCACHE_PROGRAM} base_dir=${CMAKE_SOURCE_DIR} sloppiness=include_file_mtime,include_file_ctime)
    set(CMAKE_C_COMPILER_LAUNCHER ${CCACHE_LAUNCHER})
    set(CMAKE_CXX_COMPILER_LAUNCHER ${CCACHE_LAUNCHER})
endif()

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
FetchContent_Declare(glfw
        GIT_REPOSITORY    https://github.com/glfw/glfw.git
        GIT_TAG           3.5.1
        GIT_SHALLOW       TRUE
        FIND_PACKAGE_ARGS 3.5
)
FetchContent_MakeAvailable(glfw)

set(GLM_BUILD_LIBRARY OFF)
FetchContent_Declare(glm
        GIT_REPOSITORY    https://github.com/g-truc/glm.git
        GIT_TAG           1.0.3
        GIT_SHALLOW       TRUE
        FIND_PACKAGE_ARGS
)
FetchContent_MakeAvailable(glm)

FetchContent_Declare(imgui
        GIT_REPOSITORY    https://github.com/ocornut/imgui.git
        GIT_TAG           v1.92.9b-docking
        GIT_SHALLOW       TRUE
)
FetchContent_MakeAvailable(imgui)
FetchContent_Declare(imguizmo
        GIT_REPOSITORY    https://github.com/CedricGuillemet/ImGuizmo.git
        GIT_TAG           105e4fde45e4e74aae8973d98750820ef7aca7e2
        SOURCE_SUBDIR     src
)
FetchContent_MakeAvailable(imguizmo)

FetchContent_Declare(visit_struct
        GIT_REPOSITORY    https://github.com/cbeck88/visit_struct.git
        GIT_TAG           1.2.0
        GIT_SHALLOW       TRUE
)
FetchContent_MakeAvailable(visit_struct)

set(LIBTYPE STATIC CACHE STRING "" FORCE)
set(ALSOFT_UTILS OFF CACHE BOOL "" FORCE)
set(ALSOFT_EXAMPLES OFF CACHE BOOL "" FORCE)
set(ALSOFT_TESTS OFF CACHE BOOL "" FORCE)
set(ALSOFT_INSTALL OFF CACHE BOOL "" FORCE)
set(HAVE_WFUNCTION_EFFECTS OFF CACHE BOOL "" FORCE)
set(ALSOFT_ENABLE_MODULES OFF CACHE BOOL "" FORCE)
set(ALSOFT_EAX OFF CACHE BOOL "" FORCE)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

FetchContent_Declare(openAL
        GIT_REPOSITORY    https://github.com/kcat/openal-soft.git
        GIT_TAG           7f9c6de1162b1d4604b9a2f8bcd6c53021566221
        FIND_PACKAGE_ARGS NAMES OpenAL
)
FetchContent_MakeAvailable(openAL)

include_directories(ThirdParty/)

add_library(glad STATIC ThirdParty/glad/src/gl.c)
target_include_directories(glad PUBLIC ThirdParty/glad/include)

file(GLOB MESHOPTIMIZER_SOURCES ThirdParty/meshoptimizer/*.cpp)
add_library(meshoptimizer STATIC ${MESHOPTIMIZER_SOURCES})
add_subdirectory(ThirdParty/lua-5.4.9 EXCLUDE_FROM_ALL)
add_library(imgui STATIC
        ${imgui_SOURCE_DIR}/imgui.cpp
        ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_tables.cpp
        ${imgui_SOURCE_DIR}/imgui_widgets.cpp
        ${imgui_SOURCE_DIR}/misc/cpp/imgui_stdlib.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
        ${imguizmo_SOURCE_DIR}/src/ImGuizmo.cpp
)
target_include_directories(imgui PUBLIC ${imgui_SOURCE_DIR} ${imgui_SOURCE_DIR}/backends ${imguizmo_SOURCE_DIR}/src)
target_link_libraries(imgui PUBLIC glfw)
unset(CMAKE_C_COMPILER_LAUNCHER)
unset(CMAKE_CXX_COMPILER_LAUNCHER)

# ============================================================
# 1. Define the executable
# ============================================================
file(GLOB_RECURSE SOURCE_FILES CONFIGURE_DEPENDS "Source/*.cpp")
file(GLOB_RECURSE HEADER_FILES CONFIGURE_DEPENDS "Include/*.h")
file(GLOB_RECURSE SHADER_FILES CONFIGURE_DEPENDS "Shaders/*.vert" "Shaders/*.frag" "Shaders/*.comp")

add_executable(Spurv
        ${SOURCE_FILES}
        ${SHADER_FILES})

target_sources(Spurv PUBLIC
        FILE_SET HEADERS
        BASE_DIRS Include
        FILES ${HEADER_FILES})

# Visual Studio and Qt Creator show the files in these folders, same as on disk
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${SOURCE_FILES} ${HEADER_FILES} ${SHADER_FILES})

# ============================================================
# 2. Apply settings, includes, PCH, and Build to ALL targets
# ============================================================

# Every setting below applies to these targets. Only Spurv today
set(SPURV_TARGETS Spurv)

foreach(tgt IN LISTS SPURV_TARGETS)
    target_include_directories(${tgt} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Include)
    target_include_directories(${tgt} PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}
            ${CMAKE_CURRENT_SOURCE_DIR}/ThirdParty/stb
            ${visit_struct_SOURCE_DIR}/include
    )

    target_compile_definitions(${tgt} PRIVATE SPURV_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
    target_compile_definitions(${tgt} PRIVATE ENTT_ID_TYPE=std::uint64_t)
    target_compile_definitions(${tgt} PRIVATE $<$<CONFIG:Debug>:SOL_ALL_SAFETIES_ON=1>)
    target_compile_definitions(${tgt} PRIVATE GLM_ENABLE_EXPERIMENTAL)

    target_precompile_headers(${tgt} PRIVATE
            <entt/entt.hpp> <nlohmann_json/json.hpp> <glm/glm.hpp> <glm/gtc/matrix_transform.hpp> <sol/sol.hpp>
            <glad/gl.h> <GLFW/glfw3.h> <imgui.h>
            <format> <filesystem> <iostream> <string> <vector> <memory>
            <unordered_map> <map> <optional> <chrono> <algorithm> <cmath>
            <functional> <array> <string_view>)

    # Link third-party libraries to ALL targets so they inherit include paths for PCH
    target_link_libraries(${tgt} PRIVATE glad glfw glm::glm imgui meshoptimizer liblua OpenAL::OpenAL)
endforeach()

# ============================================================
# 3. Runtime Files & Post-Build steps
# ============================================================
file(GLOB_RECURSE RUNTIME_FILES CONFIGURE_DEPENDS "Shaders/*" "Assets/*")
set(RUNTIME_STAMP "${CMAKE_CURRENT_BINARY_DIR}/RuntimeFiles.stamp")
add_custom_command(OUTPUT "${RUNTIME_STAMP}"
        COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
        "${CMAKE_SOURCE_DIR}/Shaders" "$<TARGET_FILE_DIR:Spurv>/Shaders"
        COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
        "${CMAKE_SOURCE_DIR}/Assets" "$<TARGET_FILE_DIR:Spurv>/Assets"
        COMMAND ${CMAKE_COMMAND} -E touch "${RUNTIME_STAMP}"
        DEPENDS ${RUNTIME_FILES})
add_custom_target(CopyRuntimeFiles ALL DEPENDS "${RUNTIME_STAMP}")

if (CMAKE_GENERATOR MATCHES "Ninja|Makefiles")
    set_property(TARGET Spurv APPEND PROPERTY LINK_DEPENDS "${RUNTIME_STAMP}")
else()
    add_dependencies(Spurv CopyRuntimeFiles)
endif()

if (MINGW)
    target_link_options(Spurv PRIVATE -static-libgcc -static-libstdc++)

    get_filename_component(MINGW_BIN "${CMAKE_CXX_COMPILER}" DIRECTORY)
    add_custom_command(TARGET Spurv POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${MINGW_BIN}/libwinpthread-1.dll" "$<TARGET_FILE_DIR:Spurv>")
endif()

# ============================================================
# 4. Compiler Flags & Optimizations
# ============================================================
foreach(tgt IN LISTS SPURV_TARGETS)
    if (CMAKE_GENERATOR MATCHES "Visual Studio")
        target_compile_options(${tgt} PRIVATE /MP)
    endif()

    if (MSVC)
        target_compile_options(${tgt} PRIVATE /W4 /utf-8 /Zc:__cplusplus)
        target_compile_options(${tgt} PRIVATE $<$<CONFIG:Debug>:/Zf>)
    else()
        target_compile_options(${tgt} PRIVATE -Wall -Wextra -Werror=return-type)
    endif()
endforeach()

# Link options only apply to the executable
if (MSVC)
    target_link_options(Spurv PRIVATE $<$<CONFIG:Debug>:/DEBUG:FASTLINK>)
endif()