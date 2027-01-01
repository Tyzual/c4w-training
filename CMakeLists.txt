cmake_minimum_required(VERSION 3.15)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(RAYLIB_PATH "" CACHE STRING "set to use local raylib")

include("${CMAKE_CURRENT_LIST_DIR}/cmake/findRaylib.cmake")

project(c4w-t CXX)

if(MSVC)
    add_compile_options("$<$<C_COMPILER_ID:MSVC>:/utf-8>")
    add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")
endif()

set(C4W_SRC
    src/main.cpp
    src/constant/constant.h
    src/state_machine/game_state.h
    src/state_machine/game_state.cpp
    src/game_play/core/playground.h
    src/game_play/core/playground.cpp
    src/game_play/core/block.h
    src/game_play/render/render.h
    src/game_play/render/render.cpp
    src/game_play/render/constant.h
    src/game_play/render/matrix_render.h
    src/game_play/render/matrix_render.cpp
    src/game_play/input/input.h
    src/game_play/input/input.cpp
    src/key_config/key_config.h
    src/key_config/key_config.cpp
    src/main_screen/input.h
    src/main_screen/input.cpp
    src/main_screen/render.h
    src/main_screen/render.cpp
    src/util/render_cjk.h
    src/util/render_cjk.cpp
    src/util/gamepad.h
    src/util/gamepad.cpp
    src/key_map/key_map.h
    src/key_map/key_map.cpp
)

add_executable(c4wt ${C4W_SRC})
target_include_directories(c4wt PRIVATE "${CMAKE_CURRENT_LIST_DIR}/src")
target_link_libraries(c4wt PRIVATE raylib)
if(MSVC)
    target_link_options(c4wt PRIVATE
        $<$<CONFIG:Release>:/SUBSYSTEM:WINDOWS>
        $<$<CONFIG:Release>:/ENTRY:mainCRTStartup>)
endif()

if(MSVC)
add_custom_command(TARGET c4wt POST_BUILD
                   COMMAND "${CMAKE_COMMAND}" -E copy_directory "${CMAKE_CURRENT_LIST_DIR}/asset" "${CMAKE_BINARY_DIR}/$<CONFIG>/asset")
else()
add_custom_command(TARGET c4wt POST_BUILD
                   COMMAND "${CMAKE_COMMAND}" -E copy_directory "${CMAKE_CURRENT_LIST_DIR}/asset" "${CMAKE_BINARY_DIR}/asset")
endif()

set_property(TARGET c4wt PROPERTY CXX_STANDARD 26)
