#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <shader.hpp>
#include <camera.hpp>
#include <chunk/chunk_manager.hpp>
#include <glm/glm.hpp>
#include <filesystem>
#include <iostream>
#include "raycast.hpp"
#include "texture.hpp"
#include "voxel/voxel.hpp"

void processInput(GLFWwindow* window);
void mouseCallback(GLFWwindow* window, double xPos, double yPos);
void framebufferSizeCallback(GLFWwindow* window, int width, int height);
void processVoxelInput(GLFWwindow* window, Camera& camera, ChunkManager& world);

double deltaTime = 0.00;
double lastFrame = 0.00;

int main() {
  glfwInit();

#ifdef __APPLE__
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

  GLFWwindow* window = glfwCreateWindow(Camera::getInstance().getScreenSize().x, Camera::getInstance().getScreenSize().y, "RGEngineTest", NULL, NULL);
  if (window == NULL) {
    std::cerr << "Failed to create GLFW window\n";
    glfwTerminate();
    return -1;
  }

  glfwMakeContextCurrent(window);
  glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
  glfwSetCursorPosCallback(window, mouseCallback);

  glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cerr << "Failed to initialize GLAD\n";
    glfwTerminate();
    return -1;
  }

  glEnable(GL_DEPTH_TEST);

  Shader::init("../shaders/vertex.glsl", "../shaders/fragment.glsl");

  ChunkManager manager(12);

  std::filesystem::path path = std::filesystem::absolute("build").parent_path().parent_path() / "textures" / "atlas.png";
  Texture textureAtlas(path.c_str());

  Shader::getInstance().use();

  Shader::getInstance().setInt("textureAtlas", 0);

  textureAtlas.bind(0);

  std::cerr << "HERE!\n";
  while (!glfwWindowShouldClose(window)) {

    double currentFrame = glfwGetTime();
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;

    processInput(window);
    processVoxelInput(window, Camera::getInstance(), manager);

    glClearColor(0.5f, 0.7f, 1.0f, 1.0f);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    manager.update(Camera::getInstance());

    manager.render(Shader::getInstance(), Camera::getInstance());

    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  glfwTerminate();

  return 0;
}

void processInput(GLFWwindow* window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    glfwSetWindowShouldClose(window, true);

  if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    Camera::getInstance().updatePos(glm::vec3(0.0f, 0.0f, -1.0f), deltaTime);

  if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    Camera::getInstance().updatePos(glm::vec3(-1.0f, 0.0f, 0.0f), deltaTime);

  if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    Camera::getInstance().updatePos(glm::vec3(0.0f, 0.0f, 1.0f), deltaTime);

  if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    Camera::getInstance().updatePos(glm::vec3(1.0f, 0.0f, 0.0f), deltaTime);
}

void mouseCallback(GLFWwindow* window, double xPosIn, double yPosIn) {
  Camera::getInstance().updateMouse(glm::vec2(static_cast<float>(xPosIn), static_cast<float>(yPosIn)));
}

void framebufferSizeCallback(GLFWwindow* window, int width, int height) {
  glViewport(0, 0, width, height);
}

void processVoxelInput(GLFWwindow* window, Camera& camera, ChunkManager& world) {
  static bool previousLeft = false;
  static bool previousRight = false;

  bool left = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
  bool right = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS;

  RaycastHit hit = raycastVoxels(world, camera.getPos(), camera.getFront(), 6.0f);

  if (left && !previousLeft) {
    if (hit.hit)
      world.setVoxelWorld(hit.voxelPosition, VoxelType::Air);
  }

  if (right && !previousRight) {
    if (hit.hit) {
      world.setVoxelWorld(hit.voxelPosition + hit.normal, VoxelType::Stone);
    }
  }

  previousLeft = left;
  previousRight = right;
}

