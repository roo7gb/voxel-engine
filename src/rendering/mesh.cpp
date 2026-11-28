#include <rendering/mesh.hpp>
#include <rendering/mesh_generator.hpp>
#include <rendering/vertex.hpp>
#include <glad/glad.h>
#include <cstddef>

Mesh::Mesh() {
  glGenVertexArrays(1, &VAO);
  glGenBuffers(1, &VBO);
  glGenBuffers(1, &EBO);
}

Mesh::~Mesh() {
  if (EBO)
    glDeleteBuffers(1, &EBO);
  if (VBO)
    glDeleteBuffers(1, &VBO);
  if (VAO)
    glDeleteVertexArrays(1, &VAO);
}

void Mesh::upload(const MeshData& data) {
  idxCount = static_cast<unsigned int>(data.indices.size());

  glBindVertexArray(VAO);

  glBindBuffer(GL_ARRAY_BUFFER, VBO);

  glBufferData(GL_ARRAY_BUFFER, data.vertices.size() * sizeof(Vertex), data.vertices.data(), GL_STATIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

  glBufferData(GL_ELEMENT_ARRAY_BUFFER, data.indices.size() * sizeof(unsigned int), data.indices.data(), GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));

  glEnableVertexAttribArray(0);

  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoords));

  glEnableVertexAttribArray(1);

  glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));

  glEnableVertexAttribArray(2);

  glBindVertexArray(0);
}

void Mesh::draw() const {
  if (idxCount == 0)
    return;

  glBindVertexArray(VAO);
  glDrawElements(GL_TRIANGLES, idxCount, GL_UNSIGNED_INT, nullptr);
  glBindVertexArray(0);
}

