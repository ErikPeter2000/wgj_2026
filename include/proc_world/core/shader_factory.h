#pragma once

#include <string_view>

#include "proc_world/core/shader.h"
#include "proc_world/core/utils/result.h"

namespace proc_world::graphics {

class ShaderFactory {
public:
  static utils::Result<Shader> createShaderFromFiles(std::string_view shaderName, std::string_view vertexPath, std::string_view fragmentPath);
  static utils::Result<Shader> createShaderFromSource(std::string_view shaderName, std::string_view vertexSource, std::string_view fragmentSource);
};

} // namespace proc_world::graphics
