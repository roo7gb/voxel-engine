#include "rendering/renderer.hpp"
#include "rendering/mesh.hpp"
#include "shader.hpp"
#include <glm/glm.hpp>

void drawMesh(
  const Mesh &mesh,
  const Shader& shader,
  const glm::mat4 &model,
  const glm::mat4 &view,
  const glm::mat4 &projection
) {

  shader.use();

  shader.setMat4("model", model);
  shader.setMat4("view", view);
  shader.setMat4("projection", projection);
  shader.setInt("textureAtlas", 0);

  mesh.draw();
}

