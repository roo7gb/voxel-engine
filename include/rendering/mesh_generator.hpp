#pragma once

#include <vector>
#include <voxel/voxel.hpp>
#include <glm/glm.hpp>
#include <rendering/vertex.hpp>

class Chunk;

struct MeshData {
  std::vector<Vertex> vertices;
  std::vector<unsigned int> indices;
};

MeshData generateMesh(const std::vector<Voxel>& snapshot);

