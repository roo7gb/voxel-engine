#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <rendering/mesh.hpp>
#include <rendering/mesh_generator.hpp>
#include <rendering/vertex.hpp>
#include <glad/glad.h>
#include <cstddef>
#include <stdexcept>
#include <utility>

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

void Mesh::createBuffers() {
  if (glfwGetCurrentContext() == nullptr) {
    throw std::runtime_error("No OpenGL context is current!");
  }

  if (VAO != 0)
    return;

  glGenVertexArrays(1, &VAO);
  glGenBuffers(1, &VBO);
  glGenBuffers(1, &EBO);
}

void Mesh::upload(const MeshData& data) {
  createBuffers();

  if (data.vertices.empty() || data.indices.empty()) {
    idxCount = 0;
    uploaded = true;
    return;
  }

  for (unsigned int idx : data.indices) {
    if (idx >= data.vertices.size())
      throw std::runtime_error("Mesh contains an invalid vertex index!");
  }

  glBindVertexArray(VAO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO);

  glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(data.vertices.size() * sizeof(Vertex)), data.vertices.data(), GL_STATIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

  glBufferData(GL_ELEMENT_ARRAY_BUFFER, static_cast<GLsizeiptr>(data.indices.size() * sizeof(unsigned int)), data.indices.data(), GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));

  glEnableVertexAttribArray(0);

  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoords));

  glEnableVertexAttribArray(1);

  glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));

  glEnableVertexAttribArray(2);

  glBindVertexArray(0);

  idxCount = static_cast<unsigned int>(data.indices.size());

  uploaded = true;
}

void Mesh::swap(Mesh& other) noexcept {
  std::swap(VAO, other.VAO);
  std::swap(VBO, other.VBO);
  std::swap(EBO, other.EBO);
  std::swap(idxCount, other.idxCount);
  std::swap(uploaded, other.uploaded);
}

void Mesh::draw() const {
  if (!uploaded || VAO == 0 || idxCount == 0)
    return;

  glBindVertexArray(VAO);
  glDrawElements(GL_TRIANGLES, idxCount, GL_UNSIGNED_INT, nullptr);
  glBindVertexArray(0);
}

void Mesh::release() {
  if (glfwGetCurrentContext() == nullptr)
    throw std::runtime_error("Cannot release mesh without an OpenGL context!");

  if (EBO)
    glDeleteBuffers(1, &EBO);

  if (VBO)
    glDeleteBuffers(1, &VBO);

  if (VAO)
    glDeleteVertexArrays(1, &VAO);

  VAO = 0;
  VBO = 0;
  EBO = 0;

  idxCount = 0;
  uploaded = false;
}

