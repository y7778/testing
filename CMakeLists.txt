cmake_minimum_required(VERSION 3.20)
project(CurseOfTheDark VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
set(FETCHCONTENT_QUIET OFF)

# raylib is a lightweight rendering/input library. Game logic remains our own C++.
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raylib)

add_executable(curse_of_the_dark
    src/main.cpp
    src/player.cpp
    src/world.cpp
)

target_include_directories(curse_of_the_dark PRIVATE src)
target_link_libraries(curse_of_the_dark PRIVATE raylib)

if (MSVC)
    target_compile_options(curse_of_the_dark PRIVATE /W4 /permissive-)
else()
    target_compile_options(curse_of_the_dark PRIVATE -Wall -Wextra -Wpedantic)
endif()
