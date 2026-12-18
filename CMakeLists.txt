cmake_minimum_required(VERSION 3.16)
project(lab4 CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

include(FetchContent)
FetchContent_Declare(pugixml
  GIT_REPOSITORY https://github.com/zeux/pugixml.git
  GIT_TAG v1.14)
FetchContent_MakeAvailable(pugixml)

file(GLOB LAB4_SOURCES ${CMAKE_SOURCE_DIR}/src/*.cc)
add_executable(lab4 ${LAB4_SOURCES})
target_link_libraries(lab4 PRIVATE pugixml::pugixml)

if(EMSCRIPTEN)
  # Browser build: SDL2 + SDL2_image come from Emscripten's ports, OpenGL ES 3
  # is WebGL2.  Output is a ready-to-serve site: index.html/.js/.wasm/.data.
  # Configure with:  emcmake cmake -S . -B build-web && cmake --build build-web
  set(SDL_FLAGS -sUSE_SDL=2 -sUSE_SDL_IMAGE=2 "SHELL:-s SDL2_IMAGE_FORMATS=[\"jpg\"]")
  target_compile_options(lab4 PRIVATE ${SDL_FLAGS})
  target_link_options(lab4 PRIVATE ${SDL_FLAGS}
    -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2
    -sALLOW_MEMORY_GROWTH=1
    "SHELL:--shell-file ${CMAKE_SOURCE_DIR}/web/shell.html"
    "SHELL:--preload-file ${CMAKE_SOURCE_DIR}/bin/scenes@/scenes"
    "SHELL:--preload-file ${CMAKE_SOURCE_DIR}/bin/images@/images")
  set_target_properties(lab4 PROPERTIES
    OUTPUT_NAME index
    SUFFIX .html
    LINK_DEPENDS ${CMAKE_SOURCE_DIR}/web/shell.html
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/web)
else()
  find_package(PkgConfig REQUIRED)
  pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
  pkg_check_modules(SDL2_IMAGE REQUIRED IMPORTED_TARGET SDL2_image)
  target_link_libraries(lab4 PRIVATE PkgConfig::SDL2 PkgConfig::SDL2_IMAGE)

  if(APPLE)
    find_library(OPENGL_FRAMEWORK OpenGL REQUIRED)
    target_link_libraries(lab4 PRIVATE ${OPENGL_FRAMEWORK})
  else()
    find_package(OpenGL REQUIRED)
    target_link_libraries(lab4 PRIVATE OpenGL::GL)
  endif()

  # Run from bin/ so scenes/ and images/ resolve
  set_target_properties(lab4 PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)
endif()
