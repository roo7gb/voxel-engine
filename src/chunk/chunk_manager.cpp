#include "rendering/mesh_generator.hpp"
#include "camera.hpp"
#include <glm/fwd.hpp>
#include <glm/geometric.hpp>
#include <mutex>
#include "shader.hpp"
#include <algorithm>
#include "thread_pool.hpp"
#include "chunk/chunk.hpp"
#include "chunk/chunk_coordinate.hpp"
#include "chunk/chunk_factory.hpp"
#include "chunk/chunk_manager.hpp"
#include "chunk/chunk_mesh_result.hpp"
#include "voxel/voxel.hpp"
#include <glm/glm.hpp>
#include <vector>

namespace {
  glm::vec4 planes[6];

  void updatePlanes(const glm::mat4& m) {
    // left
    planes[0] = glm::vec4(
      m[0][3] + m[0][0],
      m[1][3] + m[1][0],
      m[2][3] + m[2][0],
      m[3][3] + m[3][0]
    );

    // right
    planes[1] = glm::vec4(
      m[0][3] - m[0][0],
      m[1][3] - m[1][0],
      m[2][3] - m[2][0],
      m[3][3] - m[3][0]
    );

    // bottom
    planes[2] = glm::vec4(
      m[0][3] + m[0][1],
      m[1][3] + m[1][1],
      m[2][3] + m[2][1],
      m[3][3] + m[3][1]
    );

    // top
    planes[3] = glm::vec4(
      m[0][3] - m[0][1],
      m[1][3] - m[1][1],
      m[2][3] - m[2][1],
      m[3][3] - m[3][1]
    );

    // near
    planes[4] = glm::vec4(
      m[0][3] + m[0][2],
      m[1][3] + m[1][2],
      m[2][3] + m[2][2],
      m[3][3] + m[3][2]
    );

    // far
    planes[5] = glm::vec4(
      m[0][3] - m[0][2],
      m[1][3] - m[1][2],
      m[2][3] - m[2][2],
      m[3][3] - m[3][2]
    );

    for (int i = 0; i < 6; i++) {
      float length = glm::length(glm::vec3(planes[i]));

      planes[i] /= length;
    }
  }

  bool intersectsAABB(const glm::vec3& min, const glm::vec3& max) {

    for (int i = 0; i < 6; i++) {
      glm::vec3 positiveVertex = glm::vec3(
        planes[i].x >= 0 ? max.x : min.x,
        planes[i].y >= 0 ? max.y : min.y,
        planes[i].z >= 0 ? max.z : min.z
      );

      float distance = glm::dot(glm::vec3(planes[i]), positiveVertex) + planes[i].w;

      if (distance < 0)
        return false;
    }

    return true;
  }
};

ChunkManager::ChunkManager(unsigned int workerCount)
  : threadPool(workerCount) {}

ChunkCoordinate worldToChunk(const glm::vec3& position) {
  return {
    static_cast<int>(std::floor(position.x / static_cast<float>(CHUNK_SIZE))),
    static_cast<int>(std::floor(position.y / static_cast<float>(CHUNK_SIZE))),
    static_cast<int>(std::floor(position.z / static_cast<float>(CHUNK_SIZE)))
  };
}

Chunk* ChunkManager::getChunk(const ChunkCoordinate& coord) {
  auto it = chunks.find(coord);

  if (it == chunks.end()) {
    return nullptr;
  }

  return it->second.get();
}

VoxelType ChunkManager::getVoxelWorld(const glm::ivec3& worldPosition) {

  const ChunkCoordinate coord = worldToChunk(glm::vec3(worldPosition));

  VoxelType type;
  {
    Chunk* chunk = getChunk(coord);

    if (!chunk)
      return VoxelType::Air;

    type = chunk->getVoxel(
      worldPosition.x - coord.x * CHUNK_SIZE,
      worldPosition.y - coord.y * CHUNK_SIZE,
      worldPosition.z - coord.z * CHUNK_SIZE
    ).getType();
  }

  return type;
}

bool ChunkManager::setVoxelWorld(const glm::ivec3& worldPosition, VoxelType type) {

  const ChunkCoordinate coord = worldToChunk(glm::vec3(worldPosition));

  bool setVoxel = true;
  {
    Chunk* chunk = getChunk(coord);

    if (!chunk)
      setVoxel = false;

    int localX = worldPosition.x - coord.x * CHUNK_SIZE;
    int localY = worldPosition.y - coord.y * CHUNK_SIZE;
    int localZ = worldPosition.z - coord.z * CHUNK_SIZE;

    chunk->setVoxel(
      localX,
      localY,
      localZ,
      type
    );

    chunk->incRevision();
    invalidateNeighbors(coord, localX, localY, localZ);
  }

  return setVoxel;
}

void ChunkManager::scheduleChunkGeneration(const ChunkCoordinate& coord) {
  bool noChunk;
  {
    std::lock_guard<std::mutex> lock(chunkMutex);

    noChunk = (chunks.find(coord) != chunks.end());
  }

  if (noChunk)
    return;

  threadPool.enqueue([this, coord]() {
    auto chunk = buildChunk(glm::ivec3(coord.x, coord.y, coord.z));

    chunk->setState(ChunkState::Generating);

    {
      std::lock_guard<std::mutex> lock(chunkMutex);

      chunk->setState(ChunkState::Generated);

      chunks.emplace(coord, std::move(chunk));
    }
  });
}

void ChunkManager::scheduleMeshGeneration(const ChunkCoordinate& coord) {

  std::vector<Voxel> voxelSnapshot;
  unsigned int revision;
  bool meshing = false;
  {
    std::lock_guard<std::mutex> lock(chunkMutex);

    Chunk* chunk = getChunk(coord);
    if(chunk->getMeshState() == ChunkState::Unloaded || chunk->getState() == ChunkState::Generated) {
    
      chunk->setMeshState(ChunkState::Meshing);
      voxelSnapshot = chunk->takeSnapshot();
      revision = chunk->getRevision();
    } else {
      meshing = true;
    }
  }

  if (meshing)
    return;

  threadPool.enqueue([this, coord, voxelSnapshot, revision]() {

    MeshData meshData = generateMesh(voxelSnapshot);

    ChunkMeshResult result{
      coord,
      std::move(meshData),
      revision
    };

    {
      std::lock_guard<std::mutex> lock(completedMutex);

      completedMeshes.push(std::move(result));
    }
  });
}

void ChunkManager::processCompletedMeshes() {
  std::queue<ChunkMeshResult> results;

  {
    std::lock_guard<std::mutex> lock(completedMutex);

    std::swap(results, completedMeshes);
  }

  while (!results.empty()) {

    ChunkMeshResult result = std::move(results.front());
    results.pop();

    {
      std::lock_guard<std::mutex> lock(chunkMutex);

      Chunk* chunk = getChunk(result.coordinate);

      if (!chunk)
        continue;

      if (chunk->getRevision() != result.revision)
        continue;

      chunk->uploadMesh(result.meshData);

      chunk->setState(ChunkState::Loaded);
    }
  }
}

void ChunkManager::update(const Camera& camera) {
  ChunkCoordinate playerChunk = worldToChunk(camera.getInstance().getPos());

  for (int x = -renderDistance; x <= renderDistance; x++) {
    for (int z = -renderDistance; z <= renderDistance; z++) {
      for (int y = 0; y <= 10; y++) {
        if (x * z + z * z > renderDistance * renderDistance)
          continue;

        ChunkCoordinate coord = {
          playerChunk.x + x,
          y,
          playerChunk.z + z
        };

        scheduleChunkGeneration(coord);

      }
    }
  }

  std::vector<ChunkCoordinate> chunksToMesh;
  {
    std::lock_guard<std::mutex> lock(chunkMutex);

    for (auto it = chunks.begin(); it != chunks.end(); it++) {
      if (it->second->getState() == ChunkState::Generated || it->second->getMeshState() == ChunkState::Unloaded)
        chunksToMesh.push_back(it->first);
    }
  }

  for (auto coord : chunksToMesh) {
    scheduleMeshGeneration(coord);
  }

  processCompletedMeshes();

  unloadDistantChunks(playerChunk);
}

void ChunkManager::render(const Shader& shader, const Camera& camera) {

  glm::mat4 view = camera.getInstance().getView();
  glm::mat4 projection = camera.getInstance().getProjection();
  glm::mat4 viewProjection = projection * view;

  updatePlanes(viewProjection);

  {
    std::lock_guard<std::mutex> lock(chunkMutex);

    for (auto& [coord, chunk] : chunks) {
      if (chunk->getState() != ChunkState::Loaded && chunk->getState() != ChunkState::Updated)
        continue;

      glm::vec3 min = glm::vec3(coord.x, coord.y, coord.z) * static_cast<float>(CHUNK_SIZE);
      glm::vec3 max = min + glm::vec3(static_cast<float>(CHUNK_SIZE));

      if (!intersectsAABB(min, max))
        continue;

      chunk->render(shader, camera.getInstance().getView(), camera.getInstance().getProjection());
    }
  }
}

void ChunkManager::unloadDistantChunks(const ChunkCoordinate& playerChunk) {

  {
    std::lock_guard<std::mutex> lock(chunkMutex);

    for (auto it = chunks.begin(); it != chunks.end(); ) {

      int dx = it->first.x - playerChunk.x;
      int dz = it->first.z - playerChunk.z;

      if (dx * dx + dz * dz > (renderDistance + 2) * (renderDistance + 2)) {
        it->second->releaseMesh();
        it = chunks.erase(it);
      } else {
       ++it;
      }
    }
  }
}

void ChunkManager::invalidateNeighbors(const ChunkCoordinate& coord, int x, int y, int z) {

  if (x == 0) {
    auto chunk = getChunk({coord.x - 1, coord.y, coord.z});
    chunk->incRevision();
  }

  if (x == 15) {
    auto chunk = getChunk({coord.x + 1, coord.y, coord.z});
    chunk->incRevision();
  }
  if (y == 0) {
    auto chunk = getChunk({coord.x, coord.y - 1, coord.z});
    chunk->incRevision();
  }
  if (y == 15) {
    auto chunk = getChunk({coord.x, coord.y + 1, coord.z});
    chunk->incRevision();
  }
  if (z == 0) {
    auto chunk = getChunk({coord.x, coord.y, coord.z - 1});
    chunk->incRevision();
  }
  if (z == 15) {
    auto chunk = getChunk({coord.x, coord.y, coord.z + 1});
    chunk->incRevision();
  }
}

