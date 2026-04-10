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
    GIT_TAG        1.0.1
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(glm)

# ─── Source Files ─────────────────────────────────────────────────────────────
set(ENGINE_SOURCES
    src/core/Engine.cpp
)

# ─── Executable ───────────────────────────────────────────────────────────────
add_executable(CASTEngine
    src/main.cpp
    ${ENGINE_SOURCES}
)

# ─── Link Libraries ───────────────────────────────────────────────────────────
target_link_libraries(CASTEngine PRIVATE glm::glm)

# ─── Include Paths ────────────────────────────────────────────────────────────
target_include_directories(CASTEngine PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)