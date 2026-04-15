cmake_minimum_required(VERSION 3.22)

project(CASTEngine
    VERSION 0.1.0
    DESCRIPTION "High-performance racing simulation engine"
    LANGUAGES CXX
)

# ─── C++20 Standard ───────────────────────────────────────────────────────────
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ─── Output Directories ───────────────────────────────────────────────────────
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# ─── Compiler Warnings ────────────────────────────────────────────────────────
add_compile_options(
    -Wall
    -Wextra
    -Wpedantic
    -Wshadow
    -Wconversion
    -Wsign-conversion
    -Wnull-dereference
    -Wdouble-promotion
)

# ─── Dependencies ─────────────────────────────────────────────────────────────
include(FetchContent)

FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG        0.9.9.8
)
FetchContent_MakeAvailable(glm)

# ─── Modules ──────────────────────────────────────────────────────────────────

# Core Module
add_library(Core STATIC
    src/core/Engine.cpp
)
target_include_directories(Core PUBLIC 
    include
    ${GLM_INCLUDE_DIRS}
)

# Physics Module
add_library(Physics STATIC
    src/physics/PhysicsWorld.cpp
)
target_include_directories(Physics PUBLIC include)
target_link_libraries(Physics PUBLIC Core glm::glm)

# Renderer Module (Vulkan)
add_library(Renderer STATIC
    src/renderer/VulkanRenderer.cpp
)
target_include_directories(Renderer PUBLIC include)
target_link_libraries(Renderer PUBLIC Core)
# Note: Vulkan finding logic will be added here

# IO Module
add_library(IO STATIC
    src/io/IOHandler.cpp
)
target_include_directories(IO PUBLIC include)
target_link_libraries(IO PUBLIC Core)

# Audio Module
add_library(Audio STATIC
    src/audio/AudioSystem.cpp
)
target_include_directories(Audio PUBLIC include)
target_link_libraries(Audio PUBLIC Core)

# ─── Main Executable ──────────────────────────────────────────────────────────
add_executable(CASTEngine
    src/main.cpp
)
target_link_libraries(CASTEngine PRIVATE
    Core
    Renderer
    Physics
    IO
    Audio
)
