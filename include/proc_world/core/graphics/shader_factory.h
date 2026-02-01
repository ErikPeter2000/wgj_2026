#pragma once

#include <string_view>

#include "proc_world/core/graphics/shader.h"
#include "proc_world/core/utils/result.h"

namespace proc_world::graphics {

/// @class ShaderFactory
/// @brief Factory class for creating Shader instances.
class ShaderFactory {
public:
  /// @brief Creates a Shader from vertex and fragment shader files.
  static utils::Result<Shader> createShaderFromFiles(std::string_view shaderName, std::string_view vertexPath, std::string_view fragmentPath);
  /// @brief Creates a Shader from vertex and fragment shader source code.
  static utils::Result<Shader> createShaderFromSource(std::string_view shaderName, std::string_view vertexSource, std::string_view fragmentSource);
};

} // namespace proc_world::graphics
