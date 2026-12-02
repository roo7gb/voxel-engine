#pragma once

#include <glm/glm.hpp>

enum class CameraMovement {
  FORWARD,
  BACKWARD,
  LEFT,
  RIGHT
};

class Camera {
public:

  static Camera& getInstance();

  glm::vec3 getFront();
  glm::vec3 getPos();
  glm::mat4 getView();
  glm::mat4 getProjection();
  glm::vec2 getScreenSize();

  void setScreenSize(int width, int height);
  void setFOV(float fov);

  void updateMouse(const glm::vec2& mousePos);
  void updatePos(const glm::vec3& moveDirection, double deltaTime);
  void updateProjection();

private:

  glm::vec2 angle;
  glm::vec2 lastMousePos = glm::vec2(1280.0f, 540.0f);
  glm::vec3 position;
  glm::mat4 projection;

  int screenWidth = 2560;
  int screenHeight = 1080;
  float fov = 90;

  Camera();
  ~Camera() = default;
};

