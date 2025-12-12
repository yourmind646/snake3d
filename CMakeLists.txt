cmake_minimum_required(VERSION 3.16)

project(Snake3D LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)

# Prefer vcpkg/packaged freeglut CMake config if available.
find_package(freeglut CONFIG QUIET)
if(freeglut_FOUND)
  set(GLUT_TARGET freeglut::freeglut)
else()
  find_package(GLUT REQUIRED)
  add_library(glut_interface INTERFACE)
  target_include_directories(glut_interface INTERFACE ${GLUT_INCLUDE_DIR})
  target_link_libraries(glut_interface INTERFACE ${GLUT_LIBRARIES})
  set(GLUT_TARGET glut_interface)
endif()

add_executable(Snake3D
  src/main.cpp
)

target_link_libraries(Snake3D PRIVATE
  OpenGL::GL
  OpenGL::GLU
  ${GLUT_TARGET}
)

