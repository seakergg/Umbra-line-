cmake_minimum_required(VERSION 3.21)
project(UmbraLine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

include(FetchContent)

# SDL2: use a system install if present, otherwise download and build it.
find_package(SDL2 CONFIG QUIET)
if(NOT SDL2_FOUND)
  set(SDL_TEST OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(SDL2
    URL https://github.com/libsdl-org/SDL/releases/download/release-2.30.9/SDL2-2.30.9.zip)
  FetchContent_MakeAvailable(SDL2)
endif()

# GLM (header-only math): system install or download.
find_package(glm CONFIG QUIET)
if(NOT glm_FOUND)
  FetchContent_Declare(glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.1
    GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(glm)
endif()

find_package(OpenGL REQUIRED)

add_executable(umbra_client
  client/main.cpp
  client/inventory_ui.cpp
  engine/gl_loader.cpp
  game/inventory.cpp
  render/hud_renderer.cpp
  render/shader.cpp
  render/terrain_renderer.cpp
  world/chunk_manager.cpp
  world/terrain_chunk.cpp
  world/world_gen.cpp)

target_include_directories(umbra_client PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(umbra_client PRIVATE
  $<TARGET_NAME_IF_EXISTS:SDL2::SDL2main>
  SDL2::SDL2
  glm::glm
  OpenGL::GL)

if(MSVC)
  target_compile_options(umbra_client PRIVATE /W3)
else()
  target_compile_options(umbra_client PRIVATE -Wall -Wextra)
endif()

# Windows: copy SDL2.dll next to the executable.
if(WIN32)
  add_custom_command(TARGET umbra_client POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:umbra_client> $<TARGET_FILE_DIR:umbra_client>
    COMMAND_EXPAND_LISTS)
endif()
