cmake_minimum_required(VERSION 4.5)

project(Slalom LANGUAGES CXX)

add_executable(game
    src/core.cpp
    src/log.cpp
    src/wasm.cpp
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
    $<$<CONFIG:Debug>:-O0>
    $<$<CONFIG:Debug>:-g>
    $<$<CONFIG:Release>:-O2>
)
