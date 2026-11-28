#include <chunk/chunk_factory.hpp>
#include <memory>
#include <chunk/chunk.hpp>
#include <voxel/voxel.hpp>

std::unique_ptr<Chunk> ChunkFactory::createChunk(const glm::ivec3& position) {
  auto chunk = std::make_unique<Chunk>(position);

  // initialize terrain
  for (int x = 0; x < CHUNK_SIZE; x++) {
    for (int z = 0; z < CHUNK_SIZE; z++) {
      chunk->setVoxel(x, 0, z, VoxelType::Grass);
    }
  }

  return chunk;
}

