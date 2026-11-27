cmake_minimum_required(VERSION 3.15)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(${CMAKE_CURRENT_LIST_DIR}/cmake/findRaylib.cmake)

project(c4w-t CXX)

set(C4W_SRC
    src/main.cpp
    src/core/playground.h
    src/core/shape.h
)

add_executable(c4wt ${C4W_SRC})
target_link_libraries(c4wt PRIVATE raylib)
set_property(TARGET c4wt PROPERTY CXX_STANDARD 20)
