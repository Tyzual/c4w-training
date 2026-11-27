set(RAYLIB_VERSION 6.2)


find_package(raylib ${RAYLIB_VERSION} QUIET) # QUIET or REQUIRED

set(use_local_raylib false)
if (NOT raylib_FOUND) # If there's none, fetch and build raylib
  include(FetchContent)
  if (WIN32)
    set(RAYLIB_PATH C:\\raylib\\raylib)
    if(EXISTS ${RAYLIB_PATH})
      message(STATUS "find raylib at C:\\raylib\\raylib")
      set(FETCHCONTENT_SOURCE_DIR_RAYLIB ${RAYLIB_PATH})
      FetchContent_Declare(
        raylib
      )
      set(use_local_raylib true)
    endif()
  endif()

  if (NOT use_local_raylib)
    FetchContent_Declare(
      raylib
      DOWNLOAD_EXTRACT_TIMESTAMP OFF
      URL https://github.com/raysan5/raylib/archive/refs/tags/${RAYLIB_VERSION}.tar.gz
    )
  endif()
  FetchContent_GetProperties(raylib)
  if (NOT raylib_POPULATED) # Have we downloaded raylib yet?
    set(FETCHCONTENT_QUIET NO)
    FetchContent_MakeAvailable(raylib)
  endif()
endif()
