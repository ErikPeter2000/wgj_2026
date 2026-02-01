#pragma once

#include <cstdint>

#include <string_view>

#include "proc_world/core/graphics.h"
#include "proc_world/core/utils/result.h"

namespace proc_world::graphics {

class GraphicsFactory {
public:
  static utils::Result<Graphics> createGraphics(uint32_t width, uint32_t height, std::string_view title);
};

} // namespace proc_world::graphics
