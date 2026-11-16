cmake_minimum_required(VERSION 3.20)

project(ASCII_Renderer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

message(STATUS "Toolchain: ${CMAKE_TOOLCHAIN_FILE}")
message(STATUS "VCPKG target triplet: ${VCPKG_TARGET_TRIPLET}")

find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(FreeType REQUIRED)


file(GLOB IMGUI_SOURCES
  ${PROJECT_SOURCE_DIR}/src/imgui/*.cpp
)

include_directories(
	${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/include/imgui
)

link_libraries(
  glad::glad
  glfw
  OpenGL::GL
  Freetype::Freetype
)

add_executable(ASCII_Renderer
  src/ascii_basic.cpp
  src/shaderstuff.cpp
  ${IMGUI_SOURCES}
  shaders/ascii_basic.txt
  assets/fonts/cour.ttf
  assets/images/duck.jpg
  assets/images/rubiks.jpg
  assets/images/city.jpg
)

set_property(
    DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    PROPERTY VS_STARTUP_PROJECT ASCII_Renderer
)