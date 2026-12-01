#include <chunk/chunk.hpp>
#include <stdexcept>
#include <utility>
#include <vector>
#include <voxel/voxel.hpp>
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
  , voxels(CHUNK_SIZE * CHUNK_SIZE * CHUNK_SIZE, Voxel(VoxelType::Air)) {}

Voxel& Chunk::getVoxel(int x, int y, int z) {
  coordCheck(x, y, z);
  int idx = x + CHUNK_SIZE * (y + CHUNK_SIZE * z);
  return voxels.at(idx);
}

ChunkState Chunk::getState() const {
  return state;
}

ChunkState Chunk::getMeshState() const {
  return meshState;
}

unsigned int Chunk::getRevision() const {
  return revision;
}

glm::ivec3 Chunk::getPosition() const {
  return position;
}

void Chunk::setVoxel(int x, int y, int z, VoxelType type) {
  getVoxel(x, y, z).setType(type);
}

void Chunk::setState(ChunkState state) {
  this->state = state;
}

void Chunk::setMeshState(ChunkState state) {
  if (state == ChunkState::MeshReady || state == ChunkState::Meshing || state == ChunkState::Unloaded)
    this->state = state;
}

void Chunk::incRevision() {
  ++revision;
  meshState = ChunkState::Unloaded;
  dirty = true;
}

std::vector<Voxel> Chunk::takeSnapshot() {
  return voxels;
}

void Chunk::uploadMesh(MeshData data) {
  Mesh newMesh;
  newMesh.upload(data);

  mesh.swap(newMesh);

  meshReady = true;
  meshState = ChunkState::MeshReady;
  dirty = false;
}

void Chunk::render(
  const Shader& shader,
  const glm::mat4& view,
  const glm::mat4& projection
) {

  if (!meshReady)
    return;

  glm::mat4 model = glm::translate(
    glm::mat4(1.0f),
    glm::vec3(position * CHUNK_SIZE)
  );

  drawMesh(mesh, shader, model, view, projection);
}

void Chunk::releaseMesh() {
  mesh.release();
  meshState = ChunkState::Unloaded;
  meshReady = false;
}

