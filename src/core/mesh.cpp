#include "proc_world/core/mesh.h"

using namespace proc_world;
using namespace proc_world::mesh;

utils::Result<void> Mesh::addVertexAttribute(std::string_view name, size_t size) {
  vertexAttributes.push_back(VertexAttribute{std::string(name), size});

  floatsPerVertex += size;
  vertexCount = vertexData.size() / floatsPerVertex;

  return utils::Result<void>();
}
MeshNonIndexed::~MeshNonIndexed() {
  if (vbo) {
    glDeleteBuffers(1, &vbo);
    vbo = 0;
  }
  if (vao) {
    glDeleteVertexArrays(1, &vao);
    vao = 0;
  }
}

utils::Result<void> MeshNonIndexed::draw() const {
  if (vertexData.empty() || !vao) {
    return utils::Result<void>("MeshNonIndexed: No vertex data or VAO not initialized");
  } else {
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(vertexCount));
    glBindVertexArray(0);
    return utils::Result<void>();
  }
}

MeshNonIndexed::MeshNonIndexed(MeshNonIndexed &&other) noexcept {
  vao = other.vao;
  vbo = other.vbo;
  floatsPerVertex = other.floatsPerVertex;
  vertexCount = other.vertexCount;
  vertexData = std::move(other.vertexData);
  vertexAttributes = std::move(other.vertexAttributes);

  other.vao = 0;
  other.vbo = 0;
  other.floatsPerVertex = 0;
  other.vertexCount = 0;
}

MeshNonIndexed &MeshNonIndexed::operator=(MeshNonIndexed &&other) noexcept {
  if (this != &other) {
    vao = other.vao;
    vbo = other.vbo;
    floatsPerVertex = other.floatsPerVertex;
    vertexCount = other.vertexCount;
    vertexData = std::move(other.vertexData);
    vertexAttributes = std::move(other.vertexAttributes);

    other.vao = 0;
    other.vbo = 0;
    other.floatsPerVertex = 0;
    other.vertexCount = 0;
  }
  return *this;
}

MeshIndexed::~MeshIndexed() {
  if (ebo) {
    glDeleteBuffers(1, &ebo);
    ebo = 0;
  }
  if (vbo) {
    glDeleteBuffers(1, &vbo);
    vbo = 0;
  }
  if (vao) {
    glDeleteVertexArrays(1, &vao);
    vao = 0;
  }
}

utils::Result<void> MeshIndexed::draw() const {
  if (vertexData.empty() || !vao || !ebo) {
    return utils::Result<void>("MeshIndexed: No vertex data or VAO/EBO not initialized");
  } else {
    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(vertexCount), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
    return utils::Result<void>();
  }
}

MeshIndexed::MeshIndexed(MeshIndexed &&other) noexcept {
  vao = other.vao;
  vbo = other.vbo;
  ebo = other.ebo;
  floatsPerVertex = other.floatsPerVertex;
  vertexCount = other.vertexCount;
  vertexData = std::move(other.vertexData);
  vertexAttributes = std::move(other.vertexAttributes);
  indexData = std::move(other.indexData);

  other.vao = 0;
  other.vbo = 0;
  other.ebo = 0;
  other.floatsPerVertex = 0;
  other.vertexCount = 0;
}

MeshIndexed &MeshIndexed::operator=(MeshIndexed &&other) noexcept {
  if (this != &other) {
    vao = other.vao;
    vbo = other.vbo;
    ebo = other.ebo;
    floatsPerVertex = other.floatsPerVertex;
    vertexCount = other.vertexCount;
    vertexData = std::move(other.vertexData);
    vertexAttributes = std::move(other.vertexAttributes);
    indexData = std::move(other.indexData);

    other.vao = 0;
    other.vbo = 0;
    other.ebo = 0;
    other.floatsPerVertex = 0;
    other.vertexCount = 0;
  }
  return *this;
}
