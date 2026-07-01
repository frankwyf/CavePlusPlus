cmake_minimum_required(VERSION 3.16)
project(CavePlusPlus
    VERSION 2.0.0
    DESCRIPTION "A terminal-based cave adventure game engine in modern C++"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile_commands.json for IDE integration
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Options
option(CAVE_BUILD_TESTS "Build unit tests" ON)
option(CAVE_ENABLE_ASAN "Enable AddressSanitizer (debug builds)" OFF)
option(CAVE_ENABLE_COVERAGE "Enable code coverage instrumentation (non-MSVC)" OFF)

# Compiler warnings
if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion)
    if(CAVE_ENABLE_COVERAGE)
        add_compile_options(-O0 -g --coverage)
        add_link_options(--coverage)
    endif()
    if(CAVE_ENABLE_ASAN)
        add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
        add_link_options(-fsanitize=address)
    endif()
endif()

# Main library (for reuse in tests)
add_library(cave_engine STATIC
    src/cave.cpp
    src/location.cpp
    src/player.cpp
    src/move_command.cpp
    src/place_command.cpp
    src/throw_command.cpp
    src/explode_command.cpp
)
target_include_directories(cave_engine PUBLIC include)

# Main executable
add_executable(${PROJECT_NAME} src/main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE cave_engine)

# Tests
if(CAVE_BUILD_TESTS)
    enable_testing()
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/CMakeLists.txt")
        add_subdirectory(tests)
    else()
        message(WARNING "CAVE_BUILD_TESTS is ON, but tests/CMakeLists.txt was not found. Skipping tests.")
    endif()
endif()

# Install
install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION bin)
install(DIRECTORY include/ DESTINATION include)
