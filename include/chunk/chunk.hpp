#pragma once

#include "voxel/voxel.hpp"
#include "rendering/mesh.hpp"
#include "shader.hpp"
#include <vector>
#include <glm/glm.hpp>

constexpr int CHUNK_SIZE = 16;

enum class ChunkState {
  Unloaded,
  Generating,
  Generated,
  Meshing,
  MeshReady,
  Loaded,
  Updated
};

class Chunk {
public:

  explicit Chunk(const glm::ivec3& position);

  Voxel& getVoxel(int x, int y, int z);

  ChunkState getState() const;

  ChunkState getMeshState() const;

  unsigned int getRevision() const;

  glm::ivec3 getPosition() const;

  bool isMeshReady() const;

  bool isDirty() const;

  bool meshing() const;

  void setVoxel(int x, int y, int z, VoxelType type);

  void setState(ChunkState state);

  void setDirty(bool state);

  void setMeshJobState(bool state);

  void incRevision();

  std::vector<Voxel> takeSnapshot();

  void uploadMesh(MeshData data);

  void render(
    const Shader& shader,
    const glm::mat4& view,
    const glm::mat4& projection
  );

  void releaseMesh();

private:

  ChunkState state = ChunkState::Unloaded;

  unsigned int revision = 0;

  bool dirty = true;
  bool meshReady = false;
  bool meshJobRunning = false;

  std::vector<Voxel> voxels;

  const glm::ivec3 position;

  Mesh mesh;

  Mesh newMesh;
};

