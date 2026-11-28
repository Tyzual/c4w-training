cmake_minimum_required(VERSION 3.15)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(RAYLIB_PATH "" CACHE STRING "set to use local raylib")

include(${CMAKE_CURRENT_LIST_DIR}/cmake/findRaylib.cmake)

project(c4w-t CXX)

set(C4W_SRC
    src/main.cpp
    src/core/playground.h
    src/core/playground.cpp
    src/core/block.h
    src/constant/constant.h
)

add_executable(c4wt ${C4W_SRC})
target_include_directories(c4wt PRIVATE ${CMAKE_CURRENT_LIST_DIR}/src)
target_link_libraries(c4wt PRIVATE glfw)
target_link_libraries(c4wt PRIVATE raylib)
set_property(TARGET c4wt PROPERTY CXX_STANDARD 26)
