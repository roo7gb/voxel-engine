#include "raycast.hpp"
#include "chunk/chunk_manager.hpp"
#include "voxel/voxel.hpp"
#include <glm/fwd.hpp>
#include <glm/glm.hpp>
#include <cmath>
#include <limits>

RaycastHit raycastVoxels(ChunkManager &world, glm::vec3 origin, glm::vec3 direction, float maxDistance) {

  direction = glm::normalize(direction);

  glm::ivec3 voxel(
    static_cast<int>(std::floor(origin.x)),
    static_cast<int>(std::floor(origin.y)),
    static_cast<int>(std::floor(origin.z))
  );

  glm::ivec3 step(
    direction.x > 0 ? 1 : direction.x < 0 ? -1 : 0,
    direction.y > 0 ? 1 : direction.y < 0 ? -1 : 0,
    direction.z > 0 ? 1 : direction.z < 0 ? -1 : 0
  );

  const float infinity = std::numeric_limits<float>::infinity();

  glm::vec3 tDelta(
    step.x == 0 ? infinity : std::abs(1.0f / direction.x),
    step.y == 0 ? infinity : std::abs(1.0f / direction.y),
    step.z == 0 ? infinity : std::abs(1.0f / direction.z)
  );

  glm::vec3 tMax;

  tMax.x = step.x > 0
    ? (voxel.x + 1.0f - origin.x) / direction.x
    : step.x < 0
      ? (origin.x - voxel.x) / -direction.x
      : infinity;

  tMax.y = step.y > 0
    ? (voxel.y + 1.0f - origin.y) / direction.y
    : step.y < 0
      ? (origin.y - voxel.y) / -direction.y
      : infinity;

  tMax.z = step.z > 0
    ? (voxel.z + 1.0f - origin.z) / direction.z
    : step.z < 0
      ? (origin.z - voxel.z) / -direction.z
      : infinity;

  glm::ivec3 previous = voxel;
  glm::ivec3 normal(0);

  float distance = 0.0f;

  while (distance <= maxDistance) {

    VoxelType type = world.getVoxelWorld(voxel);

    if (type != VoxelType::Air) {
      return RaycastHit {
        true,
        voxel,
        previous,
        normal
      };
    }

    previous = voxel;

    if (tMax.x < tMax.y && tMax.x < tMax.z) {
      distance = tMax.x;
      voxel.x += step.x;
      tMax.x += tDelta.x;

      normal = glm::ivec3(-step.x, 0, 0);
    } else if (tMax.y < tMax.z) {
      distance = tMax.y;
      voxel.y += step.y;
      tMax.y += tDelta.y;

      normal = glm::ivec3(0, -step.y, 0);
    } else {
      distance = tMax.z;
      voxel.z += step.z;
      tMax.z += tDelta.z;

      normal = glm::ivec3(0, 0, -step.z);
    }
  }

  return RaycastHit{};
}

