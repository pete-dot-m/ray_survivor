cmake_minimum_required(VERSION 3.5)
project(ray_survivor C)

set(CMAKE_C_STANDARD 23) # Enable the C23 standard
set(CMAKE_C_STANDARD_REQUIRED ON) # Enable the C23 standard
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Adding Raylib
include(FetchContent)
set(FETCHCONTENT_QUIET FALSE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE) # don't build the supplied examples
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE) # don't build the supplied example games
set(GLFW_BUILD_WAYLAND ON CACHE BOOL "" FORCE) # enable wayland on linux
set(GLFW_BUILD_X11 OFF CACHE BOOL "" FORCE) # disable x11 on linux (switch these settings around as you please)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY "https://github.com/raysan5/raylib.git"
    GIT_TAG "master"
    GIT_PROGRESS TRUE
)

FetchContent_MakeAvailable(raylib)

# Game sources
file(GLOB PROJECT_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/core/*.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/ui/*.c"
)

add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})

find_package(Git QUIET)

set(GAME_VERSION "dev")

if(GIT_FOUND)
    execute_process(
        COMMAND ${GIT_EXECUTABLE} describe --tags --always --dirty
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        OUTPUT_VARIABLE GIT_VERSION
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
    )
    if(GIT_VERSION)
        set(GAME_VERSION "${GIT_VERSION}")
    endif()
endif()
target_compile_definitions(${PROJECT_NAME} PRIVATE
    GAME_VERSION="${GAME_VERSION}"
)

if(GIT_FOUND)
  execute_process(
    COMMAND ${GIT_EXECUTABLE} rev-parse --short HEAD
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    OUTPUT_VARIABLE GIT_HASH
    OUTPUT_STRIP_TRAILING_WHITESPACE
    ERROR_QUIET
  )
endif()
if(DEFINED(ENV{GITHUB_RUN_NUMBER}))
  string(APPEND GAME_VERSION
    " (build $ENV{GITHUB_RUN_NUMBER}, ${GIT_HASH})")
endif()

if(MSVC)
    # Applies to MSVC on Windows
    target_compile_options(${PROJECT_NAME} PRIVATE /W4 /WX)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    # Applies to GCC/Clang on Linux (and MinGW/Clang on Windows)
    target_compile_options(${PROJECT_NAME} PRIVATE -g -O0 -Wall -Wextra -Werror)
endif()
target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

# Release archives ship assets next to the executable.
target_compile_definitions(${PROJECT_NAME} PRIVATE
    ASSETS_PATH="$<IF:$<CONFIG:Release>,./assets/,${CMAKE_CURRENT_SOURCE_DIR}/assets/>"
)
