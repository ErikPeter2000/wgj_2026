#pragma once

#include <cstdint>

#include <string_view>

#include "proc_world/core/graphics/graphics.h"
#include "proc_world/core/utils/result.h"

namespace proc_world::graphics {

/// @class GraphicsFactory
/// @brief Factory class for creating Graphics instances.
class GraphicsFactory {
public:
  /// @brief Creates a Graphics instance with the specified window dimensions and title.
  /// @param width Width of the window.
  /// @param height Height of the window.
  /// @param title Title of the window.
  /// @return Result containing the created Graphics instance or an error message.
  static utils::Result<Graphics> createGraphics(uint32_t width,
                                                uint32_t height,
                                                std::string_view title);
};

} // namespace proc_world::graphics
