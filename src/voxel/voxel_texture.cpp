#include "voxel/voxel_texture.hpp"
#include "voxel/voxel.hpp"

VoxelTexture getVoxelTexture(VoxelType type) {
  switch (type) {
    case VoxelType::Grass:
      return {
        {0, 0}, // top
        {2, 0}, // bottom
        {1, 0}  // sides
      };

    case VoxelType::Dirt:
      return {
        {2, 0},
        {2, 0},
        {2, 0}
      };

    case VoxelType::Stone:
      return {
        {3, 0},
        {3, 0},
        {3, 0}
      };

    default:
      return {
        {0, 0},
        {0, 0},
        {0, 0}
      };
  }
}

