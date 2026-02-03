#pragma once

#include <cstdint>
#include <string>
#include <utility>

namespace proc_world::graphics {

/// @typedef TextureType
/// @brief Enum representing different types of textures.
using TextureType = enum class TextureType : uint32_t {
  RGB,
  RGBA,
  DEPTH,
};

/// @class Texture
/// @brief An abstract texture class.
struct Texture {
  uint32_t id;                        ///< OpenGL texture ID.
  uint8_t channels;                   ///< Number of color channels in the texture.
  std::pair<uint32_t, uint32_t> size; ///< Width and height of the texture.
  std::string name;                   ///< Name of the texture, for reference.
  TextureType type;                   ///< Type of the texture (RGB, RGBA, DEPTH).
};

} // namespace proc_world::graphics
