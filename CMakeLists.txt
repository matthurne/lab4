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

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
pkg_check_modules(SDL2_IMAGE REQUIRED IMPORTED_TARGET SDL2_image)
target_link_libraries(lab4 PRIVATE PkgConfig::SDL2 PkgConfig::SDL2_IMAGE)

if(APPLE)
  find_library(OPENGL_FRAMEWORK OpenGL REQUIRED)
  target_link_libraries(lab4 PRIVATE ${OPENGL_FRAMEWORK})
  target_compile_definitions(lab4 PRIVATE GL_SILENCE_DEPRECATION)
else()
  find_package(OpenGL REQUIRED)
  target_link_libraries(lab4 PRIVATE OpenGL::GL OpenGL::GLU)
endif()

# Run from bin/ so scenes/ and images/ resolve
set_target_properties(lab4 PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)
