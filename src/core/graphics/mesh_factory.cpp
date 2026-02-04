#include "proc_world/core/graphics/mesh_factory.h"

using namespace proc_world;
using namespace proc_world::graphics;

utils::Result<Mesh> MeshFactory::createMeshNonIndexed(std::vector<float> &&vertices, std::vector<VertexAttribute> &&attributes) {
  // Create mesh
  Mesh mesh;
  mesh.vertexData = std::move(vertices);
  mesh.vertexAttributes = std::move(attributes);
  mesh.indexed = false;

  // Calculate floats per vertex and vertex count
  mesh.floatsPerVertex = 0;
  for (const auto &attr : mesh.vertexAttributes) {
    mesh.floatsPerVertex += attr.size;
  }
  mesh.vertexCount = mesh.vertexData.size() / mesh.floatsPerVertex;

  // Initialize VAO, then VBO. Keep this on separate lines to preserve order.
  utils::Result<void> error = initVao(mesh);
  error |= initVbo(mesh);
  PROPAGATE_ERROR(error);

  return utils::Result<Mesh>(std::move(mesh));
}

utils::Result<Mesh> MeshFactory::createMeshIndexed(std::vector<float> &&vertices, std::vector<unsigned int> &&indices, std::vector<VertexAttribute> &&attributes) {
  // Create mesh
  Mesh mesh;
  mesh.vertexData = std::move(vertices);
  mesh.vertexAttributes = std::move(attributes);
  mesh.indices = std::move(indices);
  mesh.indexed = true;

  // Calculate floats per vertex and vertex count
  mesh.floatsPerVertex = 0;
  for (const auto &attr : mesh.vertexAttributes) {
    mesh.floatsPerVertex += attr.size;
  }
  mesh.vertexCount = mesh.indices.size();

  // Initialize buffers. Keep this on separate lines to preserve order.
  utils::Result<void> error = initVao(mesh);
  error |= initVbo(mesh);
  error |= initEbo(mesh);
  PROPAGATE_ERROR(error);

  return utils::Result<Mesh>(std::move(mesh));
}

utils::Result<Mesh> MeshFactory::createQuadMesh() {
  // Define quad vertices
  std::vector<float> vertices = {
      // positions      // texCoords
      -1.0f, 1.0f, 0.0f, 0.0f, 1.0f,
      -1.0f, -1.0f, 0.0f, 0.0f, 0.0f,
      1.0f, -1.0f, 0.0f, 1.0f, 0.0f,

      -1.0f, 1.0f, 0.0f, 0.0f, 1.0f,
      1.0f, -1.0f, 0.0f, 1.0f, 0.0f,
      1.0f, 1.0f, 0.0f, 1.0f, 1.0f};

  // Define vertex attributes
  std::vector<VertexAttribute> attributes = {
      {"position", 3}, // x, y, z
      {"texCoord", 2}  // u, v
  };

  return createMeshNonIndexed(std::move(vertices), std::move(attributes));
}

utils::Result<Mesh> MeshFactory::createCubeMesh() {
  // Define cube vertices
  std::vector<float> vertices = {
      // clang-format off
      // Position            // TexCoord   // Normals
      // Back face
      -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,   0.0f,  0.0f, -1.0f,
       0.5f,  0.5f, -0.5f,  1.0f, 1.0f,   0.0f,  0.0f, -1.0f,
       0.5f, -0.5f, -0.5f,  1.0f, 0.0f,   0.0f,  0.0f, -1.0f,
       0.5f,  0.5f, -0.5f,  1.0f, 1.0f,   0.0f,  0.0f, -1.0f,
      -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,   0.0f,  0.0f, -1.0f,
      -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,   0.0f,  0.0f, -1.0f,

      // Front face
      -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,   0.0f,  0.0f,  1.0f,
       0.5f, -0.5f,  0.5f,  1.0f, 0.0f,   0.0f,  0.0f,  1.0f,
       0.5f,  0.5f,  0.5f,  1.0f, 1.0f,   0.0f,  0.0f,  1.0f,
       0.5f,  0.5f,  0.5f,  1.0f, 1.0f,   0.0f,  0.0f,  1.0f,
      -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,   0.0f,  0.0f,  1.0f,
      -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,   0.0f,  0.0f,  1.0f,

      // Left face
      -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,  -1.0f,  0.0f,  0.0f,
      -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,  -1.0f,  0.0f,  0.0f,
      -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,  -1.0f,  0.0f,  0.0f,
      -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,  -1.0f,  0.0f,  0.0f,
      -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,  -1.0f,  0.0f,  0.0f,
      -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,  -1.0f,  0.0f,  0.0f,

      // Right face
       0.5f,  0.5f,  0.5f,  1.0f, 0.0f,   1.0f,  0.0f,  0.0f,
       0.5f, -0.5f, -0.5f,  0.0f, 1.0f,   1.0f,  0.0f,  0.0f,
       0.5f,  0.5f, -0.5f,  1.0f, 1.0f,   1.0f,  0.0f,  0.0f,
       0.5f, -0.5f, -0.5f,  0.0f, 1.0f,   1.0f,  0.0f,  0.0f,
       0.5f,  0.5f,  0.5f,  1.0f, 0.0f,   1.0f,  0.0f,  0.0f,
       0.5f, -0.5f,  0.5f,  0.0f, 0.0f,   1.0f,  0.0f,  0.0f,

      // Bottom face
      -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,   0.0f, -1.0f,  0.0f,
       0.5f, -0.5f, -0.5f,  1.0f, 1.0f,   0.0f, -1.0f,  0.0f,
       0.5f, -0.5f,  0.5f,  1.0f, 0.0f,   0.0f, -1.0f,  0.0f,
       0.5f, -0.5f,  0.5f,  1.0f, 0.0f,   0.0f, -1.0f,  0.0f,
      -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,   0.0f, -1.0f,  0.0f,
      -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,   0.0f, -1.0f,  0.0f,

      // Top face
      -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,   0.0f,  1.0f,  0.0f,
       0.5f,  0.5f,  0.5f,  1.0f, 0.0f,   0.0f,  1.0f,  0.0f,
       0.5f,  0.5f, -0.5f,  1.0f, 1.0f,   0.0f,  1.0f,  0.0f,
       0.5f,  0.5f,  0.5f,  1.0f, 0.0f,   0.0f,  1.0f,  0.0f,
      -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,   0.0f,  1.0f,  0.0f,
      -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,   0.0f,  1.0f,  0.0f
      // clang-format on
  };

  // Define vertex attributes
  std::vector<VertexAttribute>
      attributes = {
          {"position", 3}, // x, y, z
          {"texCoord", 2}, // u, v
          {"normal", 3}    // nx, ny, nz
      };

  return createMeshNonIndexed(std::move(vertices), std::move(attributes));
}

utils::Result<void>
MeshFactory::initVao(Mesh &mesh) {
  // Check if VAO is already initialized
  if (mesh.vao != 0) {
    return utils::Result<void>("VAO is already initialized");
  }

  // Generate and bind VAO
  glGenVertexArrays(1, &mesh.vao);
  glBindVertexArray(mesh.vao);

  return utils::Result<void>();
}

utils::Result<void> MeshFactory::initVbo(Mesh &mesh) {
  // Ensure VAO is initialized, and bind it
  if (!mesh.vao) {
    return utils::Result<void>("VAO must be initialized before VBO");
  }
  glBindVertexArray(mesh.vao);

  // Check if VBO is already initialized
  if (mesh.vbo != 0) {
    return utils::Result<void>("VBO is already initialized");
  }

  // Generate and bind VBO
  glGenBuffers(1, &mesh.vbo);
  glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
  glBufferData(GL_ARRAY_BUFFER,
               mesh.vertexData.size() * sizeof(float),
               mesh.vertexData.data(),
               GL_STATIC_DRAW);

  // Set up vertex attributes
  size_t offset = 0;
  for (size_t i = 0; i < mesh.vertexAttributes.size(); ++i) {
    const auto &attr = mesh.vertexAttributes[i];
    glEnableVertexAttribArray(static_cast<GLuint>(i));
    glVertexAttribPointer(static_cast<GLuint>(i),
                          static_cast<GLint>(attr.size),
                          GL_FLOAT,
                          GL_FALSE,
                          static_cast<GLsizei>(mesh.floatsPerVertex * sizeof(float)),
                          reinterpret_cast<void *>(offset * sizeof(float)));
    offset += attr.size;
  }

  // Unbind VBO and VAO
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindVertexArray(0);

  return utils::Result<void>();
}

utils::Result<void> MeshFactory::initEbo(Mesh &mesh) {
  // Ensure VAO is initialized, and bind it
  if (!mesh.vao) {
    return utils::Result<void>("VAO must be initialized before EBO");
  }
  glBindVertexArray(mesh.vao);

  // Check if EBO is already initialized
  if (mesh.ebo != 0) {
    return utils::Result<void>("EBO is already initialized");
  }

  // Generate and bind EBO
  glGenBuffers(1, &mesh.ebo);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.ebo);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER,
               mesh.indices.size() * sizeof(unsigned int),
               mesh.indices.data(),
               GL_STATIC_DRAW);

  // Unbind VAO (EBO remains bound to VAO)
  glBindVertexArray(0);

  return utils::Result<void>();
}
