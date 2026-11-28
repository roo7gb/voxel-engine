#include <chunk/chunk.hpp>
#include <stdexcept>
#include <voxel/voxel.hpp>
#include <voxel/voxel_factory.hpp>
#include <rendering/mesh_generator.hpp>
#include <rendering/mesh.hpp>
#include <rendering/renderer.hpp>
#include <glm/gtc/matrix_transform.hpp>

void coordCheck(int x, int y, int z) {
  if (x < 0 || x >= CHUNK_SIZE ||
      y < 0 || y >= CHUNK_SIZE ||
      z < 0 || z >= CHUNK_SIZE) {
    throw std::out_of_range("Voxel coordinates are out of bounds!");
  }
}

Chunk::Chunk(const glm::ivec3& position)
  : position(position)
  , voxels(CHUNK_SIZE * CHUNK_SIZE * CHUNK_SIZE, VoxelFactory::createVoxel(VoxelType::Air)) {}

Voxel& Chunk::getVoxel(int x, int y, int z) {
  coordCheck(x, y, z);
  int idx = x + CHUNK_SIZE * (y + CHUNK_SIZE * z);
  return voxels.at(idx);
}

void Chunk::setVoxel(int x, int y, int z, VoxelType type) {
  getVoxel(x, y, z).setType(type);

  meshDirty = true;
}

void Chunk::generateMesh() {
  MeshData data = MeshGenerator::generateMesh(*this);

  mesh.upload(data);

  meshDirty = false;
}

void Chunk::render(
  const glm::mat4& view,
  const glm::mat4& projection
) {

  if (meshDirty)
    generateMesh();

  glm::mat4 model = glm::translate(
    glm::mat4(1.0f),
    glm::vec3(position * CHUNK_SIZE)
  );

  drawMesh(mesh, model, view, projection);
}

