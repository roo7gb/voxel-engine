#pragma once

#include <chunk/chunk.hpp>
#include <memory>

class ChunkFactory {
public:

  static std::unique_ptr<Chunk> createChunk(const glm::ivec3& position);
};

