cmake_minimum_required(VERSION 3.22)

project(chessy_android C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# Configure raylib for Android.
set(PLATFORM Android CACHE STRING "" FORCE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

include(FetchContent)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 9b6d185ef003efaaccba74ca4250efb1e4bd6aae
)

FetchContent_MakeAvailable(raylib)

# Build Chessy as an Android native shared library.
add_library(main SHARED
    ../chess.c
    ../board.c
    ../board_state.c
    ../input.c
    ../movement.c
    ../pieces.c
    ../sound.c
    ../theme.c
    ../timer.c
)

target_compile_options(main PRIVATE
    -Wall
    -Wextra
)

target_link_libraries(main PRIVATE raylib)

target_link_options(main PRIVATE
    "-Wl,-u,ANativeActivity_onCreate"
)
