#pragma once

#include <vector>
#include <glm/glm.hpp>
#include <rendering/vertex.hpp>

class Chunk;

struct MeshData {
  std::vector<Vertex> vertices;
  std::vector<unsigned int> indices;
};

class MeshGenerator {
public:
  static MeshData generateMesh(Chunk& chunk);
};

