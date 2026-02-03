#pragma once

#include <string_view>

#include "proc_world/core/graphics/texture.h"
#include "proc_world/core/utils/result.h"

namespace proc_world::graphics {

/// @class TextureFactory
/// @brief Factory class for creating Texture instances.
class TextureFactory {
public:
  /// @brief Creates an empty texture with specified dimensions and type.
  /// @param width Width of the texture.
  /// @param height Height of the texture.
  /// @param type Type of the texture (RGB, RGBA, DEPTH).
  /// @param name Name of the texture.
  /// @return Result containing the created Texture or an error message.
  static utils::Result<Texture> createEmptyTexture(uint32_t width, uint32_t height, TextureType type, std::string_view name);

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
  static utils::Result<Texture> loadFromMemory(const unsigned char *data, uint32_t width, uint32_t height, uint8_t channels, std::string_view name, bool flip_vertical);

  /// @brief Resizes an existing texture to new dimensions.
  /// @param texture Reference to the Texture to resize.
  /// @param newWidth New width of the texture.
  /// @param newHeight New height of the texture.
  /// @return Result indicating success or failure of the resize operation.
  static utils::Result<void> resizeTexture(Texture &texture, uint32_t newWidth, uint32_t newHeight);
};

} // namespace proc_world::graphics
