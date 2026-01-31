#pragma once

#include "proc_world/core/graphics.h"
#include "proc_world/core/shader.h"
#include "proc_world/core/texture.h"
#include "proc_world/core/utils/resource_store.h"
#include "proc_world/core/utils/result.h"

namespace proc_world::graphics {

/// @class RenderSystem
/// @brief Manages the overall rendering system, including resource stores.
class RenderSystem {
public:
  utils::ResourceStore<Texture> textureStore; ///< Texture store.
  utils::ResourceStore<Shader> shaderStore;   ///< Shader program store.

  /// @brief Initializes the graphics system.
  /// @param width Width of the window.
  /// @param height Height of the window.
  /// @param title Title of the window.
  /// @return Result indicating success or failure of the initialization.
  utils::Result<void> init(int width, int height, std::string_view title);

private:
  Graphics graphics; ///< Graphics context.
};

} // namespace proc_world::graphics
