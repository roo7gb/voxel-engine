#pragma once

#include "voxel/voxel.hpp"
#include <glm/glm.hpp>

struct VoxelTexture {
  glm::ivec2 top;
  glm::ivec2 bottom;
  glm::ivec2 side;
};

VoxelTexture getVoxelTexture(VoxelType type);

