#version of cmake
cmake_minimum_required(VERSION 3.16)

#macOS only , ignored elsewhere
set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "")   # Intel and Apple Silicon
set(CMAKE_OSX_DEPLOYMENT_TARGET "10.15" CACHE STRING "")      # allow older macOS

#project name, written in C
project(chessy C)

# if no build type was chosen , use Release (optimized, -O3 on Gcc)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# use c99 standard
set(CMAKE_C_STANDARD 99)

# linux and wayland only
if(UNIX AND NOT APPLE)
    set(GLFW_BUILD_WAYLAND ON CACHE BOOL "" FORCE)
    #set(GLFW_BUILD_X11 OFF CACHE BOOL "" FORCE)
endif()

# Windows: put the C runtime inside the exe
set(CMAKE_POLICY_DEFAULT_CMP0091 NEW)   # lets raylib follow this setting too
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# download raylib , at the exact commit I use
include(FetchContent)
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 9b6d185ef003efaaccba74ca4250efb1e4bd6aae
)
FetchContent_MakeAvailable(raylib)

# tell raylib itself  it is on wayland (fixed mouse clicking)
if(UNIX AND NOT APPLE)
    target_compile_definitions(raylib PRIVATE _GLFW_WAYLAND)
endif()

# build the source file and output binary file is chess
add_executable(chess
    chess.c board.c board_state.c input.c movement.c
    pieces.c sound.c theme.c timer.c
)

# Add warnings flag . since microsoft uses different flag 
if(MSVC) 
    target_compile_options(chess PRIVATE /W4)
else()
    target_compile_options(chess PRIVATE -Wall -Wextra)
endif()

# connecting raylib to the program
target_link_libraries(chess PRIVATE raylib)


# copy assets next to the program after building
add_custom_command(TARGET chess POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:chess>/assets
)


