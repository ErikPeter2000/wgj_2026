#pragma once

#include <string_view>

#include "proc_world/core/texture.h"
#include "proc_world/core/utils/result.h"

namespace proc_world::graphics {

/// @class TextureFactory
/// @brief Factory class for creating Texture instances.
class TextureFactory {
public:
  /// @brief Loads a texture from a file.
  /// @param filepath Path to the texture file.
  /// @param flip_vertical Whether to flip the texture vertically.
  /// @return Result containing the created Texture or an error message.
  static utils::Result<Texture> loadFromFile(std::string_view filepath, bool flip_vertical);

  /// @brief Loads a texture from memory.
  /// @param data Pointer to the texture data in memory.
  /// @param width Width of the texture.
  /// @param height Height of the texture.
  /// @param channels Number of color channels in the texture data.
  /// @param name Name of the texture.
  /// @param flip_vertical Whether to flip the texture vertically.
  /// @return Result containing the created Texture or an error message.
  static utils::Result<Texture> loadFromMemory(const unsigned char *data, int width, int height, int channels, std::string_view name, bool flip_vertical);
};

} // namespace proc_world::graphics
