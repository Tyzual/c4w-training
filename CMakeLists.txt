cmake_minimum_required(VERSION 3.15)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(RAYLIB_PATH "" CACHE STRING "set to use local raylib")

include(${CMAKE_CURRENT_LIST_DIR}/cmake/findRaylib.cmake)

project(c4w-t CXX)

if (MSVC)
    add_compile_options("$<$<C_COMPILER_ID:MSVC>:/utf-8>")
    add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")
endif()

set(C4W_SRC
    src/main.cpp
    src/core/playground.h
    src/core/playground.cpp
    src/core/block.h
    src/constant/constant.h
    src/render/render.h
    src/render/render.cpp
    src/render/constant.h
    src/render/matrix_render.h
    src/render/matrix_render.cpp
    src/input/input.h
    src/input/input.cpp
)

add_executable(c4wt ${C4W_SRC})
target_include_directories(c4wt PRIVATE ${CMAKE_CURRENT_LIST_DIR}/src)
target_link_libraries(c4wt PRIVATE raylib)
set_property(TARGET c4wt PROPERTY CXX_STANDARD 26)
