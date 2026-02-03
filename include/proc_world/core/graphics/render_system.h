#pragma once

#include "proc_world/core/game_objects/scene.h"
#include "proc_world/core/graphics/graphics.h"
#include "proc_world/core/graphics/material.h"
#include "proc_world/core/graphics/post_processor.h"
#include "proc_world/core/graphics/shader.h"
#include "proc_world/core/graphics/texture.h"
#include "proc_world/core/input/input_handler.h"
#include "proc_world/core/utils/resource_store.h"
#include "proc_world/core/utils/result.h"

namespace proc_world::graphics {

/// @struct ResizeRequest
/// @brief Stores information about a pending window resize request.
struct ResizeRequest {
  bool pending = false; ///< True if a resize is requested.
  int width = 0;        ///< Requested window width.
  int height = 0;       ///< Requested window height.
};

/// @class RenderSystem
/// @brief Manages the overall rendering system, including resource stores.
class RenderSystem {
public:
  utils::ResourceStore<Texture> textureStore;                       ///< Texture store.
  utils::ResourceStore<Shader> shaderStore;                         ///< Shader program store.
  utils::ResourceStore<Material> materialStore;                     ///< Material store.
  utils::ResourceStore<graphics::Mesh> meshStore;                   ///< Mesh store.
  std::optional<std::unique_ptr<input::InputHandler>> inputHandler; ///< Input handler.

  /// @brief Destructor - cleans up GL resources while context is still active.
  ~RenderSystem();

  /// @brief Initializes the graphics system.
  /// @param width Width of the window.
  /// @param height Height of the window.
  /// @param title Title of the window.
  /// @return Result indicating success or failure of the initialization.
  utils::Result<void> init(uint32_t width, uint32_t height, std::string_view title, bool postProcess = false);

  /// @brief Sets the input handler for processing input events.
  /// @param handler The input handler to set.
  void setInputHandler(input::InputHandler &&handler);

  /// @brief Performs a full frame pass.
  ///
  /// Performs the following:
  ///  1. Event polling.
  ///  2. Input processing.
  ///  3. Scene preparation.
  ///  4. Mesh rendering.
  ///  5. Buffer swapping.
  /// @return Result indicating success or failure of the frame pass.
  utils::Result<void> framePass(game_objects::Scene &scene);

  /// @brief Returns whether the window should close.
  /// @return True if the window should close, false otherwise.
  inline bool shouldClose() {
    return graphics.shouldClose();
  }

private:
  Graphics graphics;           ///< Graphics context.
  PostProcessor postProcessor; ///< Post-processing system.
  float lastTime = 0.0f;       ///< Time of the last frame.
  float deltaTime = 0.0f;      ///< Time difference between the last two frames.
  ResizeRequest resizeRequest; ///< Pending resize request.

  /// @brief Utility to resize a framebuffer object (FBO) and associated textures.
  /// @param width New width.
  /// @param height New height.
  /// @param fboId Framebuffer object ID to resize.
  /// @return Result indicating success or failure of the resize operation.
  utils::Result<void> resizePostProcessor(uint32_t width, uint32_t height, PostProcessor &postProcessor);

  /// @brief GLFW framebuffer size callback.
  static void framebufferSizeCallback(GLFWwindow* window, int width, int height);

  /// @brief Registers the framebuffer size callback with the graphics window.
  utils::Result<void> registerFramebufferResizeHandler(Graphics& graphics, RenderSystem* renderSystem, GLFWframebuffersizefun callback);

  /// @brief Draws the mesh associated with the given game object.
  /// @param gameObject The game object whose mesh is to be drawn.
  /// @param cameraGameObject The GameObject that owns the camera component.
  /// @param scene The scene containing light sources.
  /// @return Result indicating success or failure of the draw operation.
  utils::Result<void> drawGameObject(const game_objects::GameObject &gameObject, game_objects::GameObject &cameraGameObject, game_objects::Scene &scene);

  /// @brief Binds light data to a shader for rendering.
  /// @param shader The shader to bind light data to.
  /// @param scene The scene containing light sources.
  /// @param cameraGameObject The camera game object for view position.
  /// @return Result indicating success or failure of the operation.
  utils::Result<void> bindLightsToShader(const Shader &shader, game_objects::Scene &scene, game_objects::GameObject &cameraGameObject);

  /// @brief Draws the post-processed scene to the default framebuffer.
  /// @param postProcessor The post-processor containing the post-process material, mesh and frame buffer.
  /// @return Result indicating success or failure of the post-process draw operation.
  utils::Result<void> drawPostProcess(PostProcessor &postProcessor);

  /// @brief Creates a screen-aligned quad mesh.
  /// @return Result containing the created mesh.
  utils::Result<Mesh> createScreenQuad();

  /// @brief Sets up post-processing framebuffer object (FBO).
  /// @param width Width of the FBO.
  /// @param height Height of the FBO.
  /// @return Result containing the created FBO ID.
  utils::Result<uint32_t> createPostProcessFbo(uint32_t width, uint32_t height);

  /// @brief Binds all textures of a material to the shader.
  /// @param material The material whose textures are to be bound.
  /// @param shader The shader to bind the textures to.
  /// @return Result indicating success or failure of the texture binding operation.
  utils::Result<void> bindMaterialTextures(const Material &material, const Shader &shader);
};

} // namespace proc_world::graphics
