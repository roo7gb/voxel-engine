#pragma once

#include "chunk/chunk.hpp"
#include <noise/module/perlin.h>

class TerrainGenerator {
public:

  TerrainGenerator();

  int getHeight(int worldX, int worldZ) const;

  void generateTerrain(Chunk& chunk);

private:

  int baseHeight = 32;

  noise::module::Perlin noise;

  float smallScaleAmp = 10.0f;
  float medScaleAmp = 4.0f;
  float largeScaleAmp = 8.0f;

  float medScaleScale = 1.25;
  float largeScaleScale = 1.5f;

  float getNoise(float x, float z) const;
};

