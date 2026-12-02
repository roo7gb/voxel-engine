#pragma once

#include "chunk/chunk_manager.hpp"
#include <glm/glm.hpp>

struct RaycastHit {

  bool hit = false;

  glm::ivec3 voxelPosition;

  // previous empty voxel
  glm::ivec3 previousPosition;

  glm::ivec3 normal;
};

RaycastHit raycastVoxels(ChunkManager& world, glm::vec3 origin, glm::vec3 direction, float maxDistance);

