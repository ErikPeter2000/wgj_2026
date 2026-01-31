# Untitled Game

Procedural world test in C++.

## Class Diagram

```mermaid
classDiagram
    class Chunk {
        +ChunkCoord chunkPosition
        +VoxelGrid voxels
    }

    class VoxelGrid {
        -std::array<uint8_t, N*N*N> densities
        +uint8_t getDensity(glm::ivec3)
        +void setDensity(glm::ivec3 position, uint8_t value)
    }

    class World {
        +std::unordered_map<ChunkCoord, Chunk> chunks
    }

    class ChunkMesher {
        <<abstract>>
        +std::expected<Mesh, std::string> meshChunk(Chunk *chunk)
    }

    class MarchingCubesChunkMesher {
        +std::expected<Mesh, std::string> meshChunk(Chunk *chunk)
    }

    class MeshFactory {
        +std::expected<Mesh, std::string> createMeshNonIndexed(std::vector<VertexAttribute> vertexAttributes, std::vector<float> &&vertexData)
        +std::expected<Mesh, std::string> createMeshIndexed(std::vector<VertexAttribute> vertexAttributes, std::vector<float> &&vertexData, std::vector<uint32_t> &&indexData)
    }

    class MeshNonIndexed {
        -std::vector<VertexAttribute> vertexAttributes
        -std::vector<float> vertexData
        -GLuint VAO
        -GLuint VBO
    }

    class MeshIndexed {
        -std::vector<VertexAttribute> vertexAttributes
        -std::vector<float> vertexData
        -GLuint VAO
        -GLuint VBO
        -GLuint EBO
    }

    class Mesh {
        <<abstract>>
        -std::vector<VertexAttribute> vertexAttributes
        -std::vector<float> vertexData
        -GLuint VAO
        -GLuint VBO
    }

    class VertexAttribute {
        +std::string name
        +uint8_t size
    }

    Chunk *-- VoxelGrid : owns
    World *-- Chunk : owns

    ChunkMesher <|-- MarchingCubesChunkMesher : derives
    ChunkMesher ..> MeshFactory : calls
    ChunkMesher ..> Chunk : receives

    MeshFactory ..> MeshIndexed : instanciates
    MeshFactory ..> MeshNonIndexed : instanciates

    %% Mesh <|-- MeshNonIndexed : derives
    %% Mesh <|-- MeshIndexed : derives
    %% VertexAttribute *-- Mesh : owns

```
