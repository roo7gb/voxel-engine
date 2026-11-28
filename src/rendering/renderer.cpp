#include <rendering/renderer.hpp>
#include <rendering/mesh.hpp>
#include <shader.hpp>
#include <glm/glm.hpp>

void drawMesh(
  const Mesh &mesh,
  const glm::mat4 &model,
  const glm::mat4 &view,
  const glm::mat4 &projection
) {

  Shader::getInstance().use();

  Shader::getInstance().setMat4("model", model);
  Shader::getInstance().setMat4("view", view);
  Shader::getInstance().setMat4("projection", projection);

  mesh.draw();
}

