cmake_minimum_required(VERSION 3.20)
project(VoxelEngine LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(OpenGL_GL_PREFERENCE GLVND)

find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

find_path(LIBNOISE_INCLUDE_DIR noise/noise.h)
find_library(LIBNOISE_LIBRARY NAMES noise)

add_library(stb INTERFACE)
target_include_directories(stb INTERFACE "$ENV{STB_INCLUDE_DIR}")

add_executable(${PROJECT_NAME} src/main.cpp src/glad.c src/shader.cpp src/camera.cpp src/voxel/voxel.cpp src/chunk/chunk.cpp src/chunk/chunk_factory.cpp src/rendering/mesh_generator.cpp src/rendering/mesh.cpp src/rendering/renderer.cpp src/chunk/chunk_manager.cpp src/thread_pool.cpp src/chunk/terrain_generator.cpp src/voxel/voxel_texture.cpp src/texture.cpp src/check_gl_err.cpp)

target_link_libraries(${PROJECT_NAME} PRIVATE glfw)
target_link_libraries(${PROJECT_NAME} PRIVATE glm::glm)
target_link_libraries(${PROJECT_NAME} PRIVATE stb)
target_link_libraries(${PROJECT_NAME} PRIVATE ${LIBNOISE_LIBRARY})
target_include_directories(${PROJECT_NAME} PRIVATE include)
target_include_directories(${PROJECT_NAME} PRIVATE ${LIBNOISE_INCLUDE_DIR})

