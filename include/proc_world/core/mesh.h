#pragma once

#include <string>

#ifndef GLAD_GL_H
#include <glad/glad.h>

#include <GLFW/glfw3.h>
#endif

#include "utils/result.h"

namespace proc_world::mesh {

/// @struct VertexAttribute
/// @brief Represents a vertex attribute with its name and size.
///
/// Intended for use in defining float attributes.
struct VertexAttribute {
  std::string name; ///< Name of the vertex attribute.
  size_t size;      ///< Size of the vertex attribute in number of floats.
};

/// @class Mesh
/// @brief Abstract base class for 3D meshes.
class Mesh {
  friend class MeshFactory;

public:
  virtual ~Mesh() = default; ///< Virtual destructor.

  /// @brief Draws the mesh.
  /// @return Result indicating success or failure of the draw operation.
  virtual utils::Result<void> draw() const = 0;

  /// @brief Adds a vertex attribute to the mesh.
  /// @param name Name of the vertex attribute.
  /// @param size Size of the vertex attribute in number of floats.
  /// @return Result indicating success or failure of the operation.
  utils::Result<void> addVertexAttribute(std::string_view name, size_t size);

protected:
  /// @brief Default constructor.
  Mesh() : vao(0), vbo(0), floatsPerVertex(0), vertexCount(0) {};

  unsigned int vao; ///< Vertex Array Object.
  unsigned int vbo; ///< Vertex Buffer Object.

  size_t floatsPerVertex; ///< Number of floats per vertex. Must be updated when adding attributes.
  size_t vertexCount;     ///< Number of vertices. Must be updated when adding attributes or modifying vertex data.

  std::vector<float> vertexData;                 ///< Raw vertex float data.
  std::vector<VertexAttribute> vertexAttributes; ///< List of vertex attributes.
};

/// @class MeshNonIndexed
/// @brief Class for non-indexed 3D meshes.
///
/// Draws vertices in sequential order.
/// Each vertex is unique and not shared between triangles.
class MeshNonIndexed : public Mesh {
  friend class MeshFactory;

public:
  /// @brief Destructor.
  ~MeshNonIndexed() override;

  /// @brief Draws the non-indexed mesh.
  /// @return Result indicating success or failure of the draw operation.
  utils::Result<void> draw() const override;

  /// @brief Move constructor.
  MeshNonIndexed(MeshNonIndexed &&other) noexcept;

  /// @brief Move assignment operator.
  MeshNonIndexed &operator=(MeshNonIndexed &&other) noexcept;

  MeshNonIndexed(const MeshNonIndexed &) = delete;            ///< Delete copy constructor.
  MeshNonIndexed &operator=(const MeshNonIndexed &) = delete; ///< Delete copy assignment.

protected:
  /// @brief Default constructor.
  MeshNonIndexed() : Mesh() {};
};

/// @class MeshIndexed
/// @brief Class for indexed 3D meshes.
///
/// Draws vertices based on an index buffer.
/// Vertices can be shared between triangles using indices.
class MeshIndexed : public Mesh {
  friend class MeshFactory;

public:
  /// @brief Destructor.
  ~MeshIndexed() override;

  /// @brief Draws the indexed mesh.
  /// @return Result indicating success or failure of the draw operation.
  utils::Result<void> draw() const override;

  /// @brief Move constructor.
  MeshIndexed(MeshIndexed &&other) noexcept;

  /// @brief Move assignment operator.
  MeshIndexed &operator=(MeshIndexed &&other) noexcept;

  MeshIndexed(const MeshIndexed &) = delete;            ///< Delete copy constructor.
  MeshIndexed &operator=(const MeshIndexed &) = delete; ///< Delete copy assignment.

protected:
  /// @brief Default constructor.
  MeshIndexed() : Mesh(), ebo(0) {};

private:
  unsigned int ebo;                    ///< Element Buffer Object.
  std::vector<unsigned int> indexData; ///< Index data.
};

} // namespace proc_world::mesh
