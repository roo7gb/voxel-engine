#pragma once

#include <rendering/mesh_generator.hpp>

class Mesh {
public:

  Mesh();

  ~Mesh();

  Mesh(const Mesh&) = delete;
  Mesh& operator=(const Mesh&) = delete;

  void upload(const MeshData& data);

  void draw() const;

private:

  unsigned int VAO = 0;
  unsigned int VBO = 0;
  unsigned int EBO = 0;

  unsigned int idxCount = 0;
};

