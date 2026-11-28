#pragma once

#include <voxel/voxel.hpp>
#include <rendering/mesh.hpp>
#include <vector>
#include <glm/glm.hpp>

constexpr int CHUNK_SIZE = 16;

class Chunk {
public:

  explicit Chunk(const glm::ivec3& position);

  Voxel& getVoxel(int x, int y, int z);

  void setVoxel(int x, int y, int z, VoxelType type);

  void generateMesh();

  void render(
    const glm::mat4& view,
    const glm::mat4& projection
  );

private:

  std::vector<Voxel> voxels;

  const glm::ivec3 position;

  Mesh mesh;

  bool meshDirty = true;
};

