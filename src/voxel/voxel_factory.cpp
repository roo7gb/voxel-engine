#include <voxel/voxel_factory.hpp>
#include <voxel/voxel.hpp>

Voxel VoxelFactory::createVoxel(VoxelType type) {
  return Voxel(type);
}

