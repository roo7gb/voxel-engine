#pragma once

#include <voxel/voxel.hpp>

class VoxelFactory {
public:
  static Voxel createVoxel(VoxelType type);
};

