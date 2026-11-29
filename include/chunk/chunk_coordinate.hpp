#pragma once

#include <cstddef>
#include <functional>

struct ChunkCoordinate {
  int x;
  int y;
  int z;

  bool operator==(const ChunkCoordinate& other) const {
    return x == other.x &&
           y == other.y &&
           z == other.z;
  }
};

struct ChunkCoordinateHash {
  std::size_t operator()(const ChunkCoordinate& coord) const {
    std::size_t h1 = std::hash<int>{}(coord.x);
    std::size_t h2 = std::hash<int>{}(coord.y);
    std::size_t h3 = std::hash<int>{}(coord.z);

    return h1 & (h2 << 1) ^ (h3 << 2);
  }
};

