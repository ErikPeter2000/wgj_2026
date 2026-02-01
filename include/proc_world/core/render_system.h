#pragma once

#include "proc_world/core/graphics.h"
#include "proc_world/core/material.h"
#include "proc_world/core/scene.h"
#include "proc_world/core/shader.h"
#include "proc_world/core/texture.h"
#include "proc_world/core/utils/resource_store.h"
#include "proc_world/core/utils/result.h"

namespace proc_world::graphics {

/// @class RenderSystem
/// @brief Manages the overall rendering system, including resource stores.
class RenderSystem {
public:
  utils::ResourceStore<Texture> textureStore;     ///< Texture store.
  utils::ResourceStore<Shader> shaderStore;       ///< Shader program store.
  utils::ResourceStore<Material> materialStore;   ///< Material store.
  utils::ResourceStore<graphics::Mesh> meshStore; ///< Mesh store.

  /// @brief Initializes the graphics system.
  /// @param width Width of the window.
  /// @param height Height of the window.
  /// @param title Title of the window.
  /// @return Result indicating success or failure of the initialization.
  utils::Result<void> init(int width, int height, std::string_view title);

  /// @brief Performs a full frame pass.
  ///
  /// Performs the following:
  ///  1. Event polling.
  ///  2. Input processing.
  ///  3. Scene preparation.
  ///  4. Mesh rendering.
  ///  5. Buffer swapping.
  /// @return Result indicating success or failure of the frame pass.
  utils::Result<void> framePass(object_system::Scene &scene);

  /// @brief Returns whether the window should close.
  /// @return True if the window should close, false otherwise.
  inline bool shouldClose() {
    return graphics.shouldClose();
  }

private:
  Graphics graphics; ///< Graphics context.

  /// @brief Draws the mesh associated with the given game object.
  /// @param gameObject The game object whose mesh is to be drawn.
  /// @return Result indicating success or failure of the draw operation.
  utils::Result<void> drawGameObject(object_system::GameObject &gameObject);
};

} // namespace proc_world::graphics
