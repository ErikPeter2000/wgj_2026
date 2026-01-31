#pragma once

#include <string_view>

#include "proc_world/core/texture.h"
#include "proc_world/core/utils/result.h"

namespace proc_world::graphics {

class TextureFactory {
public:
  static utils::Result<Texture> loadFromFile(std::string_view filepath, bool flip_vertical);
  static utils::Result<Texture> loadFromMemory(const unsigned char *data, int width, int height, int channels, std::string_view name, bool flip_vertical);
};

} // namespace proc_world::graphics
