cmake_minimum_required(VERSION 3.20)
project(VoxelEngine LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(OpenGL_GL_PREFERENCE GLVND)

find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

add_library(stb INTERFACE)
target_include_directories(stb INTERFACE "$ENV{STB_INCLUDE_DIR}")

add_executable(${PROJECT_NAME} src/main.cpp src/glad.c src/shader.cpp src/camera.cpp src/voxel/voxel.cpp src/voxel/voxel_factory.cpp src/chunk/chunk.cpp src/chunk/chunk_factory.cpp src/rendering/mesh_generator.cpp src/rendering/mesh.cpp src/rendering/renderer.cpp)

target_link_libraries(${PROJECT_NAME} PRIVATE glfw)
target_link_libraries(${PROJECT_NAME} PRIVATE glm::glm)
target_link_libraries(${PROJECT_NAME} PRIVATE stb)
target_include_directories(${PROJECT_NAME} PRIVATE include)

