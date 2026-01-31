#pragma once

#include <cstdint>
#include <glm/glm.hpp>
#include <string>
#include <string_view>

#include "proc_world/core/utils/result.h"

namespace proc_world::graphics {

/// @class Shader
/// @brief Represents an OpenGL shader program.
class Shader {
public:
  /// @brief Constructor.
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

  /// @brief Sets a uniform integer in the shader program.
  /// @param name Name of the uniform variable.
  /// @param value Integer value to set.
  /// @return Result indicating success or failure of the operation.
  utils::Result<void> setUniformInt(std::string_view name, int value) const;

  /// @brief Sets a uniform float in the shader program.
  /// @param name Name of the uniform variable.
  /// @param value Float value to set.
  /// @return Result indicating success or failure of the operation.
  utils::Result<void> setUniformFloat(std::string_view name, float value) const;

  /// @brief Sets a uniform 3D vector in the shader program.
  /// @param name Name of the uniform variable.
  /// @param vector GLM 3D vector to set.
  /// @return Result indicating success or failure of the operation.
  utils::Result<void> setUniformVec3(std::string_view name, const glm::vec3 &vector) const;

  /// @brief Sets a uniform 4x4 matrix in the shader program.
  /// @param name Name of the uniform variable.
  /// @param matrix GLM 4x4 matrix to set.
  /// @return Result indicating success or failure of the operation.
  utils::Result<void> setUniformMat4(std::string_view name, const glm::mat4 &matrix) const;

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
