#include "chunk/terrain_generator.hpp"
#include "chunk/chunk.hpp"
#include "voxel/voxel.hpp"
#include <noise/module/perlin.h>

TerrainGenerator::TerrainGenerator() {
  noise.SetFrequency(0.01);
}

float TerrainGenerator::getNoise(float x, float z) const {
  float height = 0.0f;

  height += noise.GetValue(x, 0.00, z) * smallScaleAmp;

  height += noise.GetValue((x * medScaleScale), 0.00, (z * medScaleScale)) * medScaleAmp;

  height += noise.GetValue((x * largeScaleScale), 0.00, (z * largeScaleScale)) * largeScaleAmp;

  return height;
}

int TerrainGenerator::getHeight(int worldX, int worldZ) const {
  float value = getNoise(static_cast<float>(worldX), static_cast<float>(worldZ));

  float height = baseHeight + static_cast<int>(value);

  return height > 0 ? height : 1;
}

void TerrainGenerator::generateTerrain(Chunk& chunk) {
  glm::ivec3 chunkPosition = chunk.getPosition();

  for (int x = 0; x < CHUNK_SIZE; x++) {
    for (int z = 0; z < CHUNK_SIZE; z++) {
      int worldX = chunkPosition.x * CHUNK_SIZE + x;
      int worldZ = chunkPosition.z * CHUNK_SIZE + z;

      int height = getHeight(worldX, worldZ);

      for (int y = 0; y < 16; y++) {
        int worldY = chunkPosition.y * CHUNK_SIZE + y;

        if (worldY > height)
          chunk.setVoxel(x, y, z, VoxelType::Air);
        else if (worldY == height)
            chunk.setVoxel(x, y, z, VoxelType::Grass);
        else if (worldY >= height - 3)
            chunk.setVoxel(x, y, z, VoxelType::Dirt);
        else
         chunk.setVoxel(x, y, z, VoxelType::Stone);
      }
    }
  }
}

