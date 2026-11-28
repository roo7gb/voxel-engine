#pragma once

#include <glm/glm.hpp>
#include <cstdint>

enum class VoxelType :  uint8_t {
  Air = 0,
  Grass,
  Dirt,
  Stone
};

class Voxel {
public:

  explicit Voxel(VoxelType type = VoxelType::Air);

  VoxelType getType() const;
  void setType(VoxelType type);

  bool solid() const;
  bool transparent() const;
  bool active() const;

private:

  VoxelType type;
};

