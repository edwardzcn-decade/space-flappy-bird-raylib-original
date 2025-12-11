cmake_minimum_required(VERSION 3.21)
project(space-flappy-bird-raylib-app LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(raylib QUIET)
if(NOT raylib_FOUND)
  include(FetchContent)
  set(FETCHCONTENT_QUIET OFF)
  set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
  set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(
    raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
  )
  FetchContent_MakeAvailable(raylib)
endif()

add_executable(space-flappy-bird
  src/main.cpp
  src/game_menu.cpp
  src/game_play.cpp
  src/game_file.cpp
)

target_link_libraries(space-flappy-bird PRIVATE raylib)

target_compile_definitions(space-flappy-bird PRIVATE
  $<$<BOOL:${APPLE}>:GL_SILENCE_DEPRECATION>
)

if(MSVC)
  target_compile_options(space-flappy-bird PRIVATE /W4)
else()
  target_compile_options(space-flappy-bird PRIVATE -Wall -Wextra -Wpedantic)
endif()
