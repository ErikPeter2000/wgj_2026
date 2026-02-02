#include "proc_world/core/graphics/mesh.h"

using namespace proc_world;
using namespace proc_world::graphics;

Mesh::~Mesh() {
  if (vbo != 0) {
    glDeleteBuffers(1, &vbo);
    vbo = 0;
  }
  if (vao != 0) {
    glDeleteVertexArrays(1, &vao);
    vao = 0;
  }
  if (ebo != 0) {
    glDeleteBuffers(1, &ebo);
    ebo = 0;
  }
}

Mesh::Mesh(Mesh &&other) noexcept
    : indexed(other.indexed),
      vao(other.vao),
      vbo(other.vbo),
      ebo(other.ebo),
      vertexAttributes(std::move(other.vertexAttributes)),
      vertexData(std::move(other.vertexData)),
      floatsPerVertex(other.floatsPerVertex),
      vertexCount(other.vertexCount),
      indices(std::move(other.indices)) {
  other.vao = 0;
  other.vbo = 0;
  other.ebo = 0;
}

Mesh &Mesh::operator=(Mesh &&other) noexcept {
  if (this != &other) {
    if (vbo != 0) {
      glDeleteBuffers(1, &vbo);
    }
    if (vao != 0) {
      glDeleteVertexArrays(1, &vao);
    }
    if (ebo != 0) {
      glDeleteBuffers(1, &ebo);
    }

    indexed = other.indexed;
    vao = other.vao;
    vbo = other.vbo;
    ebo = other.ebo;
    vertexAttributes = std::move(other.vertexAttributes);
    vertexData = std::move(other.vertexData);
    floatsPerVertex = other.floatsPerVertex;
    vertexCount = other.vertexCount;
    indices = std::move(other.indices);

    other.vao = 0;
    other.vbo = 0;
    other.ebo = 0;
  }
  return *this;
}

utils::Result<void> Mesh::draw() const {
  glBindVertexArray(vao);
  if (indexed) {
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, 0);
  } else {
    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(vertexCount));
  }
  glBindVertexArray(0);
  return utils::Result<void>();
}

utils::Result<void> Mesh::addVertexAttribute(std::string_view name, size_t size) {
  vertexAttributes.push_back(VertexAttribute{std::string(name), size});

  floatsPerVertex += size;
  vertexCount = vertexData.size() / floatsPerVertex;

  return utils::Result<void>();
}
