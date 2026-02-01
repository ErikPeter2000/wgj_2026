#pragma once

#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

#include "proc_world/core/graphics/shader.h"
#include "proc_world/core/graphics/texture.h"
#include "proc_world/core/utils/handle.h"

namespace proc_world::graphics {

/// @typedef MaterialValue
/// @brief A variant type representing possible material uniform values.
using MaterialValue = std::variant<
    float,
    int,
    bool,
    glm::vec2,
    glm::vec3,
    glm::vec4,
    glm::mat3,
    /// @class GraphicsFactory
    glm::mat4>;

/// @struct Material
/// @brief Represents a material with associated shader, textures, and uniform values.
struct Material {
  utils::Handle<Shader> shader;                                 ///< Shader program associated with the material.
  std::vector<utils::Handle<graphics::Texture>> textures;       ///< Textures associated with the material.
  std::unordered_map<std::string, MaterialValue> uniformValues; ///< Material uniforms values.
};

} // namespace proc_world::graphics
