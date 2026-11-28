#include <voxel/voxel.hpp>

Voxel::Voxel(VoxelType type)
  : type(type) {}

VoxelType Voxel::getType() const {
  return this->type;
}

void Voxel::setType(VoxelType type) {
  this->type = type;
}

bool Voxel::solid() const {
  return this->type != VoxelType::Air;
}

bool Voxel::transparent() const {
  return this->type != VoxelType::Air;
}

bool Voxel::active() const {
  return this->type != VoxelType::Air;
}

