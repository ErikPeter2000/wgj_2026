#pragma once

#include <cstdint>
#include <glm/glm.hpp>
#include <string>
#include <string_view>
#include <vector>

#include "proc_world/core/utils/result.h"

namespace proc_world::graphics {

/// @class Shader
/// @brief Represents an OpenGL shader program.
class Shader {
public:
  /// @brief Default constructor.
  Shader() : programId(0), name("") {}

  /// @brief Constructor.
  /// @param id OpenGL shader program ID.
  /// @param name Name of the shader program.
  Shader(uint32_t id, std::string_view name) : programId(id), name(name) {}

  /// @brief Destructor.
  ~Shader();

  /// @brief Move constructor.
  Shader(Shader &&other) noexcept;

  /// @brief Move assignment operator.
  Shader &operator=(Shader &&other) noexcept;

  Shader(const Shader &) = delete;            ///< Disable copy constructor.
  Shader &operator=(const Shader &) = delete; ///< Disable copy assignment operator.

  /// @brief Binds the shader program for use.
  /// @return Result indicating success or failure of the bind operation.
  utils::Result<void> bind() const;

  /// @brief Checks if a uniform variable exists in the shader program.
  /// @param name Name of the uniform variable.
  /// @return Result indicating success or failure of the operation.
  utils::Result<bool> hasUniform(std::string_view name) const;

  /// @brief Sets a uniform integer in the shader program.
  /// @param name Name of the uniform variable.
  /// @param value Integer value to set.
  /// @return Result indicating success or failure of the operation.
  utils::Result<void> setUniform(std::string_view name, int value) const;

  /// @brief Sets a uniform float in the shader program.
  /// @param name Name of the uniform variable.
  /// @param value Float value to set.
  /// @return Result indicating success or failure of the operation.
  utils::Result<void> setUniform(std::string_view name, float value) const;

  /// @brief Sets a uniform 2D vector in the shader program.
  /// @param name Name of the uniform variable.
  /// @param vector GLM 2D vector to set.
  /// @return Result indicating success or failure of the operation.
  utils::Result<void> setUniform(std::string_view name, const glm::vec2 &vector) const;

  /// @brief Sets a uniform 3D vector in the shader program.
  /// @param name Name of the uniform variable.
  /// @param vector GLM 3D vector to set.
  /// @return Result indicating success or failure of the operation.
  utils::Result<void> setUniform(std::string_view name, const glm::vec3 &vector) const;

  /// @brief Sets a uniform 4D vector in the shader program.
  /// @param name Name of the uniform variable.
  /// @param vector GLM 4D vector to set.
  /// @return Result indicating success or failure of the operation.
  utils::Result<void> setUniform(std::string_view name, const glm::vec4 &vector) const;

  /// @brief Sets a uniform 4x4 matrix in the shader program.
  /// @param name Name of the uniform variable.
  /// @param matrix GLM 4x4 matrix to set.
  /// @return Result indicating success or failure of the operation.
  utils::Result<void> setUniform(std::string_view name, const glm::mat4 &matrix) const;

  /// @brief Sets a boolean uniform in the shader program.
  /// @param name Name of the uniform variable.
  /// @param value Boolean value to set.
  /// @return Result indicating success or failure of the operation.
  utils::Result<void> setUniform(std::string_view name, bool value) const;

  /// @brief Sets a texture unit uniform in the shader program.
  /// @param unit Texture unit index.
  /// @param name Name of the uniform variable.
  /// @param id OpenGL texture ID.
  /// @return Result indicating success or failure of the operation.
  utils::Result<void> setTexture(uint8_t unit, std::string_view name, uint32_t id) const;

  /// @brief Sets a uniform array of 3D vectors in the shader program.
  /// @param name Name of the uniform array variable.
  /// @param vectors Vector of GLM 3D vectors to set.
  /// @return Result indicating success or failure of the operation.
  utils::Result<void> setUniformVec3Array(std::string_view name,
                                          const std::vector<glm::vec3> &vectors) const;

  /// @brief Sets a uniform array of floats in the shader program.
  /// @param name Name of the uniform array variable.
  /// @param values Vector of float values to set.
  /// @return Result indicating success or failure of the operation.
  utils::Result<void> setUniformFloatArray(std::string_view name,
                                           const std::vector<float> &values) const;

  /// @brief Gets the ID of the shader program.
  /// @return OpenGL shader program ID.
  inline uint32_t getProgramId() const noexcept { return programId; }

  /// @brief Gets the name of the shader program.
  /// @return Name of the shader program.
  inline std::string_view getName() const noexcept { return name; }

private:
  uint32_t programId; ///< OpenGL shader program ID.
  std::string name;   ///< Name of the shader program, for reference.
};

} // namespace proc_world::graphics
