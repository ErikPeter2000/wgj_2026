#pragma once

#include <string>

#ifndef GLAD_GL_H
#include <glad/glad.h>

#include <GLFW/glfw3.h>
#endif

#include "proc_world/core/utils/result.h"

namespace proc_world::graphics {

/// @struct VertexAttribute
/// @brief Represents a vertex attribute with its name and size.
///
/// Intended for use in defining float attributes and the structure of vertex data.
///
struct VertexAttribute {
  std::string name; ///< Name of the vertex attribute.
  size_t size;      ///< Size of the vertex attribute in number of floats.
};

/// @class Mesh
/// @brief Represents a 3D mesh with vertex attributes and data.
class Mesh {
  friend class MeshFactory;

public:
  /// @brief Constructor.
  Mesh() : indexed(false), vao(0), vbo(0), ebo(0), floatsPerVertex(0), vertexCount(0),
           vertexData{}, vertexAttributes{}, indices{} {}

  /// @brief Destructor.
  ~Mesh();

  /// @brief Move constructor.
  Mesh(Mesh &&other) noexcept;

  /// @brief Move assignment operator.
  Mesh &operator=(Mesh &&other) noexcept;

  Mesh(const Mesh &) = delete;            ///< Disable copy constructor.
  Mesh &operator=(const Mesh &) = delete; ///< Disable copy assignment.

  /// @brief Draws the mesh.
  /// @return Result indicating success or failure of the draw operation.
  utils::Result<void> draw() const;

  /// @brief Adds a vertex attribute to the mesh.
  /// @param name Name of the vertex attribute.
  /// @param size Size of the vertex attribute in number of floats.
  /// @return Result indicating success or failure of the operation.
  utils::Result<void> addVertexAttribute(std::string_view name, size_t size);

private:
  bool indexed;                                  ///< Indicates if the mesh is indexed.
  uint32_t vao;                                  ///< Vertex Array Object.
  uint32_t vbo;                                  ///< Vertex Buffer Object.
  uint32_t ebo;                                  ///< Element Buffer Object (for indexed meshes).
  std::vector<float> vertexData;                 ///< Raw vertex float data.
  std::vector<VertexAttribute> vertexAttributes; ///< List of vertex attributes.
  std::vector<unsigned int> indices;             ///< Index data for indexed meshes.

  size_t floatsPerVertex; ///< Number of floats per vertex. Must be updated when adding attributes.
  size_t vertexCount;     ///< Number of vertices. Must be updated when adding attributes or modifying vertex data.
};

}; // namespace proc_world::graphics
