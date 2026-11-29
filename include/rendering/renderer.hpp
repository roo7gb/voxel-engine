#pragma once

#include <rendering/mesh.hpp>
#include <shader.hpp>
#include <glm/glm.hpp>

void drawMesh(
  const Mesh& mesh,
  const Shader& shader,
  const glm::mat4& model,
  const glm::mat4& view,
  const glm::mat4& projection
);

