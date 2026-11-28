#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/ext/vector_int3.hpp>
#include <rendering/mesh_generator.hpp>
#include <array>
#include <chunk/chunk.hpp>
#include <glm/glm.hpp>

namespace {
  constexpr std::array<glm::vec3, 6> normals = {
    glm::vec3( 0,  1,  0), // top
    glm::vec3( 0, -1,  0), // bottom
    glm::vec3(-1,  0,  0), // left
    glm::vec3( 1,  0,  0), // right
    glm::vec3( 0,  0,  1), // front
    glm::vec3( 0,  0, -1)  // back
  };

  constexpr std::array<glm::ivec3, 6> direction = {
    glm::ivec3( 0,  1,  0),
    glm::ivec3( 0, -1,  0),
    glm::ivec3(-1,  0,  0),
    glm::ivec3( 1,  0,  0),
    glm::ivec3( 0,  0,  1),
    glm::ivec3( 0,  0, -1)
  };

  constexpr std::array<std::array<glm::vec3, 4>, 6> faceVertices = {{
    {{
      {0, 1, 1},
      {1, 1, 1},
      {1, 1, 0},
      {0, 1, 0}
    }},
    {{
      {0, 0, 0},
      {1, 0, 0},
      {1, 0, 1},
      {0, 0, 1}
    }},
    {{
      {0, 0, 0},
      {0, 0, 1},
      {0, 1, 1},
      {0, 1, 0}
    }},
    {{
      {1, 0, 1},
      {1, 0, 0},
      {1, 1, 0},
      {1, 1, 1}
    }},
    {{
      {0, 0, 1},
      {1, 0, 1},
      {0, 1, 0},
      {1, 1, 0}
    }},
    {{
      {1, 0, 0},
      {0, 0, 0},
      {0, 1, 0},
      {1, 1, 0}
    }}
  }};

  constexpr std::array<glm::vec2, 4> texCoords = {{
    {0.0f, 0.0f},
    {1.0f, 0.0f},
    {1.0f, 1.0f},
    {0.0f, 1.0f}
  }};

  constexpr unsigned int faceIndices[] = {
    0, 1, 2,
    2, 3, 0
  };
};

MeshData MeshGenerator::generateMesh(Chunk& chunk) {
  MeshData mesh;

  for (int x = 0; x < CHUNK_SIZE; x++) {
    for (int y = 0; y < CHUNK_SIZE; y++) {
      for (int z = 0; z < CHUNK_SIZE; z++) {
        const Voxel& voxel = chunk.getVoxel(x, y, z);

        if (!voxel.solid())
          continue;

        for (int face = 0; face < 6; face++) {
          glm::ivec3 neighbor = glm::ivec3(x, y, z) + direction[face];

          bool neighborSolid = false;
          if (neighbor.x >= 0 && neighbor.x < CHUNK_SIZE &&
              neighbor.y >= 0 && neighbor.y < CHUNK_SIZE &&
              neighbor.z >= 0 && neighbor.z < CHUNK_SIZE) {
            neighborSolid = chunk.getVoxel(neighbor.x, neighbor.y, neighbor.z).solid();
          }

          if (neighborSolid)
            continue;

          unsigned int start = static_cast<unsigned int>(mesh.vertices.size());

          for (int i = 0; i < 4; i++) {
            Vertex vertex;
            vertex.position = glm::vec3(x, y, z) + faceVertices[face][i];
            vertex.texCoords = texCoords[i];
            vertex.normal = normals[face];
            mesh.vertices.push_back(vertex);
          }

          for (unsigned int idx : faceIndices) {
            mesh.indices.push_back(start + idx);
          }
        }
      }
    }
  }

  return mesh;
}

