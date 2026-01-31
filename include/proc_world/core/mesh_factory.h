#pragma once

#include <memory>
#include <vector>

#include "proc_world/core/mesh.h"

namespace proc_world::mesh {

/// @class MeshFactory
/// @brief Factory class for creating mesh instances.
class MeshFactory {
public:
  /// @brief Creates a non-indexed mesh.
  ///
  /// @param vertices Vector of vertex data.
  /// @param attributes Vector of vertex attributes.
  /// @return A unique pointer to the created MeshNonIndexed instance.
  static utils::Result<std::unique_ptr<Mesh>> createMeshNonIndexed(std::vector<float> &&vertices, std::vector<VertexAttribute> &&attributes);

  /// @brief Creates an indexed mesh.
  ///
  /// @param vertices Vector of vertex data.
  /// @param indices Vector of index data.
  /// @param attributes Vector of vertex attributes.
  /// @return A unique pointer to the created MeshIndexed instance.
  static utils::Result<std::unique_ptr<Mesh>> createMeshIndexed(std::vector<float> &&vertices, std::vector<unsigned int> &&indices, std::vector<VertexAttribute> &&attributes);

  /// @brief Creates a non-indexed quad mesh with position and texture coordinates.
  ///
  /// Position attribute: 3 floats (x, y, z)
  /// Texture coordinate attribute: 2 floats (u, v)
  ///
  /// @return A unique pointer to the created MeshNonIndexed quad instance.
  static utils::Result<std::unique_ptr<Mesh>> createQuadMesh();

private:
  /// @brief Initialises the VAO.
  /// @return Result indicating success or failure of the VAO initialization.
  static utils::Result<void> initVao(Mesh &mesh);

  /// @brief Initialises the VBO.
  /// @return Result indicating success or failure of the VBO initialization.
  static utils::Result<void> initVbo(Mesh &mesh);

  /// @brief Initialises the EBO.
  /// @return Result indicating success or failure of the EBO initialization.
  static utils::Result<void> initEbo(MeshIndexed &mesh);
};

} // namespace proc_world::mesh
