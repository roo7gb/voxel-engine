#pragma once

#include <chunk/chunk.hpp>
#include <chunk/chunk_coordinate.hpp>
#include <chunk/chunk_mesh_result.hpp>
#include <camera.hpp>
#include <shader.hpp>
#include <thread_pool.hpp>
#include <unordered_map>
#include <memory>
#include <mutex>

class ChunkManager {
public:

  ChunkManager(unsigned int workerCount);

  Chunk* getChunk(const ChunkCoordinate& coord);

  void scheduleChunkGeneration(const ChunkCoordinate& coord);

  void scheduleMeshGeneration(const ChunkCoordinate& coord);

  void processCompletedMeshes();

  void createChunk(const ChunkCoordinate& coord);

  void removeChunk(const ChunkCoordinate& coord);

  void update(const Camera& camera);

  void render(const Shader& shader, const Camera& camera);

private:

  std::unordered_map<ChunkCoordinate, std::unique_ptr<Chunk>, ChunkCoordinateHash> chunks;

  std::mutex chunkMutex;

  int renderDistance = 8;

  ThreadPool threadPool;

  std::queue<ChunkMeshResult> completedMeshes;

  std::mutex completedMutex;

  void unloadDistantChunks(const ChunkCoordinate& playerChunk);
};

