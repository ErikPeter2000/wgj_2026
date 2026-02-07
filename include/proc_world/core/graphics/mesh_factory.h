#pragma once

#include <vector>

#include "proc_world/core/graphics/mesh.h"

namespace proc_world::graphics {

/// @class MeshFactory
/// @brief Factory class for creating mesh instances.
class MeshFactory {
public:
  /// @brief Creates a non-indexed mesh.
  ///
  /// Vertex data is provided as a flat vector of floats. Each vertex defines exactly one triangle.
  ///
  /// @param vertices Vector of vertex data.
  /// @param attributes Vector of vertex attributes.
  /// @return Result containing the created Mesh or an error message.
  static utils::Result<Mesh> createMeshNonIndexed(std::vector<float> &&vertices,
                                                  std::vector<VertexAttribute> &&attributes);

  /// @brief Creates an indexed mesh.
  ///
  /// An index list is provided to define the order of vertex usage. This allows for vertex reuse.
  /// This can save memory. Note that for some meshes, although vertex positions may be duplicated,
  /// other attributes such as normals may differ, requiring separate vertices.
  ///
  /// @param vertices Vector of vertex data.
  /// @param indices Vector of index data.
  /// @param attributes Vector of vertex attributes.
  /// @return Result containing the created Mesh or an error message.
  static utils::Result<Mesh> createMeshIndexed(std::vector<float> &&vertices,
                                               std::vector<unsigned int> &&indices,
                                               std::vector<VertexAttribute> &&attributes);

  /// @brief Creates a non-indexed quad mesh with position and texture coordinates.
  ///
  /// Position attribute: 3 floats (x, y, z)
  /// Texture coordinate attribute: 2 floats (u, v)
  ///
  /// @return Result containing the created quad Mesh or an error message.
  static utils::Result<Mesh> createQuadMesh();

  /// @brief Creates a unit non-indexed cube mesh with position, texture coordinates, and normals.
  ///
  /// Position attribute: 3 floats (x, y, z)
  /// Texture coordinate attribute: 2 floats (u, v)
  /// Normal attribute: 3 floats (nx, ny, nz)
  ///
  /// @return Result containing the created cube Mesh or an error message.
  static utils::Result<Mesh> createCubeMesh();

private:
  /// @brief Initialises the VAO.
  /// @param mesh The mesh to initialise the VAO for.
  /// @return Result indicating success or failure of the VAO initialization.
  static utils::Result<void> initVao(Mesh &mesh);

  /// @brief Initialises the VBO.
  /// @param mesh The mesh to initialise the VBO for.
  /// @return Result indicating success or failure of the VBO initialization.
  static utils::Result<void> initVbo(Mesh &mesh);

  /// @brief Initialises the EBO.
  /// @param mesh The mesh to initialise the EBO for.
  /// @return Result indicating success or failure of the EBO initialization.
  static utils::Result<void> initEbo(Mesh &mesh);
};

} // namespace proc_world::graphics
