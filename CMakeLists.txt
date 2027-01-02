cmake_minimum_required(VERSION 4.5)

project(Slalom LANGUAGES CXX)

add_executable(game
    src/camera.cpp
    src/core.cpp
    src/course.cpp
    src/err.cpp
    src/game.cpp
    src/geom.cpp
    src/gfx.cpp
    src/input.cpp
    src/log.cpp
    src/math.cpp
    src/mem.cpp
    src/platformWasm.cpp
    src/player.cpp
    src/rand.cpp
    src/str.cpp
    src/time.cpp
)

set_target_properties(game PROPERTIES
    SUFFIX ".wasm"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/www"
)

target_compile_features(game PRIVATE 
    cxx_std_20
)
target_compile_options(game PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Werror
    $<$<CONFIG:Debug>:-O0>
    $<$<CONFIG:Debug>:-g>
    $<$<CONFIG:Release>:-O2>
)
