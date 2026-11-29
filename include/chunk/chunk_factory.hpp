#pragma once

#include <chunk/chunk.hpp>
#include <memory>

std::unique_ptr<Chunk> buildChunk(const glm::ivec3& position);

