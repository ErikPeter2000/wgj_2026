#include <glad/glad.h>

#include "proc_world/core/graphics/shader.h"

using namespace proc_world;
using namespace proc_world::graphics;

/// @brief Macro to check if the shader program is initialized.
#define CHECK_SHADER_INITIALIZED()                                   \
  if (programId == 0) {                                              \
    return utils::Result<void>("Shader program is not initialized"); \
  }

/// @brief Macro to check if a uniform location is valid.
#define CHECK_UNIFORM_LOCATION(loc, name, shaderName)                             \
  if (loc == -1) {                                                                \
    return utils::Result<void>(std::format("Uniform '{}' not found in shader {}", \
                                           name,                                  \
                                           shaderName));                          \
  }

Shader::~Shader() {
  if (programId != 0) {
    glDeleteProgram(programId);
    programId = 0;
  }
}

Shader::Shader(Shader &&other) noexcept
    : programId(other.programId), name(std::move(other.name)) {
  // Invalidate the moved-from object
  other.programId = 0;
}

Shader &Shader::operator=(Shader &&other) noexcept {
  // Invalidate the moved-from object
  if (this != &other) {
    if (programId != 0) {
      glDeleteProgram(programId);
    }
    programId = other.programId;
    name = std::move(other.name);
    other.programId = 0;
  }
  return *this;
}

utils::Result<void> Shader::bind() const {
  // Check the shader and bind it
  CHECK_SHADER_INITIALIZED()
  glUseProgram(programId);
  return utils::Result<void>();
}

utils::Result<bool> Shader::hasUniform(std::string_view name) const {
  // Check the shader and the uniform location
  if (programId == 0) {
    return utils::Result<bool>("Shader program is not initialized");
  }
  GLint location = glGetUniformLocation(programId, name.data());
  return utils::Result<bool>(location != -1);
}

utils::Result<void> Shader::setUniform(std::string_view name, int value) const {
  CHECK_SHADER_INITIALIZED()
  GLint location = glGetUniformLocation(programId, name.data());
  CHECK_UNIFORM_LOCATION(location, name, this->name)
  glUniform1i(location, value);
  return utils::Result<void>();
}

utils::Result<void> Shader::setUniform(std::string_view name, float value) const {
  CHECK_SHADER_INITIALIZED()
  GLint location = glGetUniformLocation(programId, name.data());
  CHECK_UNIFORM_LOCATION(location, name, this->name)
  glUniform1f(location, value);
  return utils::Result<void>();
}

utils::Result<void> Shader::setUniform(std::string_view name, const glm::vec2 &vector) const {
  CHECK_SHADER_INITIALIZED()
  GLint location = glGetUniformLocation(programId, name.data());
  CHECK_UNIFORM_LOCATION(location, name, this->name)
  glUniform2fv(location, 1, &vector[0]);
  return utils::Result<void>();
}

utils::Result<void> Shader::setUniform(std::string_view name, const glm::vec3 &vector) const {
  CHECK_SHADER_INITIALIZED()
  GLint location = glGetUniformLocation(programId, name.data());
  CHECK_UNIFORM_LOCATION(location, name, this->name)
  glUniform3fv(location, 1, &vector[0]);
  return utils::Result<void>();
}

utils::Result<void> Shader::setUniform(std::string_view name, const glm::vec4 &vector) const {
  CHECK_SHADER_INITIALIZED()
  GLint location = glGetUniformLocation(programId, name.data());
  CHECK_UNIFORM_LOCATION(location, name, this->name)
  glUniform4fv(location, 1, &vector[0]);
  return utils::Result<void>();
}

utils::Result<void> Shader::setUniform(std::string_view name, const glm::mat4 &matrix) const {
  CHECK_SHADER_INITIALIZED()
  GLint location = glGetUniformLocation(programId, name.data());
  CHECK_UNIFORM_LOCATION(location, name, this->name)
  glUniformMatrix4fv(location, 1, GL_FALSE, &matrix[0][0]);
  return utils::Result<void>();
}

utils::Result<void> Shader::setUniform(std::string_view name, bool value) const {
  CHECK_SHADER_INITIALIZED()
  GLint location = glGetUniformLocation(programId, name.data());
  CHECK_UNIFORM_LOCATION(location, name, this->name)
  glUniform1i(location, static_cast<int>(value));
  return utils::Result<void>();
}

utils::Result<void> Shader::setTexture(uint8_t unit, std::string_view name, uint32_t id) const {
  CHECK_SHADER_INITIALIZED()
  glActiveTexture(GL_TEXTURE0 + static_cast<unsigned int>(unit));
  glBindTexture(GL_TEXTURE_2D, id);
  return setUniform(name, static_cast<int>(unit));
}

utils::Result<void> Shader::setUniformVec3Array(std::string_view name, const std::vector<glm::vec3> &vectors) const {
  CHECK_SHADER_INITIALIZED()
  GLint location = glGetUniformLocation(programId, name.data());
  CHECK_UNIFORM_LOCATION(location, name, this->name)
  glUniform3fv(location, static_cast<GLsizei>(vectors.size()), &vectors[0][0]);
  return utils::Result<void>();
}

utils::Result<void> Shader::setUniformFloatArray(std::string_view name, const std::vector<float> &values) const {
  CHECK_SHADER_INITIALIZED()
  GLint location = glGetUniformLocation(programId, name.data());
  CHECK_UNIFORM_LOCATION(location, name, this->name)
  glUniform1fv(location, static_cast<GLsizei>(values.size()), values.data());
  return utils::Result<void>();
}
