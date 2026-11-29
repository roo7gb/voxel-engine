#pragma once

#include <chunk/chunk_coordinate.hpp>
#include <rendering/mesh_generator.hpp>

struct ChunkMeshResult {
  ChunkCoordinate coordinate;
  MeshData meshData;
  unsigned int revision;
};

