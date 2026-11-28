#include <camera.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/glm.hpp>
#include <glm/trigonometric.hpp>

constexpr float SENSITIVITY = 0.002f;
constexpr float SPEED = 20;
constexpr float NEAR_PLANE = 0.1f;
constexpr float FAR_PLANE = 200.0f;

Camera::Camera() {
  projection = glm::perspective(glm::radians(fov), (float)screenWidth / screenHeight, NEAR_PLANE, FAR_PLANE);
  position = glm::vec3(0, 50, 0);
}

Camera& Camera::getInstance() {
  static Camera instance;
  return instance;
}

glm::vec3 Camera::getFront() {
  return glm::vec3(
    cos(angle.x) * cos(angle.y),
    sin(angle.y),
    sin(angle.x) * cos(angle.y)
  );
}

glm::vec3 Camera::getPos() {
  return position;
}

glm::mat4 Camera::getView() {
  glm::vec3 front = getFront();

  return glm::lookAt(position, position + front, glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::mat4 Camera::getProjection() {
  return projection;
}

glm::vec2 Camera::getScreenSize() {
  return glm::vec2(screenWidth, screenHeight);
}

void Camera::setScreenSize(int width, int height) {
  screenHeight = height;
  screenWidth = width;

  updateProjection();
}

void Camera::setFOV(float fov) {
  this->fov = fov;

  updateProjection();
}

void Camera::updateMouse(const glm::vec2& mousePos) {
  glm::vec2 offset = glm::vec2(mousePos.x - lastMousePos.x, lastMousePos.y - mousePos.y);
  lastMousePos = mousePos;
  angle += offset * SENSITIVITY;
  angle.y = glm::clamp(angle.y, glm::radians(-89.0f), glm::radians(89.0f));
}

void Camera::updatePos(const glm::vec3& moveDirection, double deltaTime) {
  glm::vec3 front = glm::normalize(getFront());
  glm::vec3 right = glm::normalize(glm::cross(front, glm::vec3(0.0f, 1.0f, 0.0f)));
  glm::vec3 up = glm::normalize(glm::cross(right, front));

  position += up * moveDirection.y * SPEED * (float)deltaTime;
  position += front * moveDirection.z * -SPEED * (float)deltaTime;
  position += right * moveDirection.x * SPEED * (float)deltaTime;
}

void Camera::updateProjection() {
  projection = glm::perspective(glm::radians(fov), (float)screenWidth / screenHeight, NEAR_PLANE, FAR_PLANE);
}

