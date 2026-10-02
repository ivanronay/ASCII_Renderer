cmake_minimum_required(VERSION 3.20)

project(LearnOpenGL LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

message(STATUS "Toolchain: ${CMAKE_TOOLCHAIN_FILE}")
message(STATUS "VCPKG target triplet: ${VCPKG_TARGET_TRIPLET}")

find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)

add_executable(CreateWindow
  src/createwindow.cpp
  src/shaderstuff.cpp
  shaders/basic.txt
)

target_include_directories(CreateWindow PRIVATE
	${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(CreateWindow PRIVATE
  glad::glad
  glfw
  OpenGL::GL
)