cmake_minimum_required(VERSION 3.20)

project(LearnOpenGL LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

message(STATUS "Toolchain: ${CMAKE_TOOLCHAIN_FILE}")
message(STATUS "VCPKG target triplet: ${VCPKG_TARGET_TRIPLET}")

find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(FreeType REQUIRED)

include_directories(
	${PROJECT_SOURCE_DIR}/include
)

link_libraries(
  glad::glad
  glfw
  OpenGL::GL
  Freetype::Freetype
)

add_executable(CreateWindow
  src/createwindow.cpp
  src/shaderstuff.cpp
  shaders/basic.txt
)

add_executable(FunctionGraph
  src/functiongraph.cpp
  src/shaderstuff.cpp
  shaders/canvas.txt
)

add_executable(ASCIIbasic
  src/ascii_basic.cpp
  src/shaderstuff.cpp
  shaders/ascii_basic.txt
  assets/fonts/cour.ttf
  assets/images/duck.jpg
)