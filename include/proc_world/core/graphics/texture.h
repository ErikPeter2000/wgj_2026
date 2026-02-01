#pragma once

#include <cstdint>
#include <string>
#include <utility>

namespace proc_world::graphics {

/// @class Texture
/// @brief An abstract texture class.
struct Texture {
  uint32_t id;                        ///< OpenGL texture ID.
  uint8_t channels;                   ///< Number of color channels in the texture.
  std::pair<uint32_t, uint32_t> size; ///< Width and height of the texture.
  std::string name;                   ///< Name of the texture, for reference.
};

} // namespace proc_world::graphics
