#include "chunk/chunk_factory.hpp"
#include <memory>
#include "chunk/chunk.hpp"
#include "chunk/terrain_generator.hpp"

namespace {
  TerrainGenerator generator;
}

std::unique_ptr<Chunk> buildChunk(const glm::ivec3& position) {
  auto chunk = std::make_unique<Chunk>(position);

  // initialize terrain
  generator.generateTerrain(*chunk);

  return chunk;
}

