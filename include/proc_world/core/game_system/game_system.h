#pragma once

#include "proc_world/core/game_objects/scene.h"
#include "proc_world/core/graphics/graphics.h"
#include "proc_world/core/graphics/material.h"
#include "proc_world/core/graphics/post_processor.h"
#include "proc_world/core/graphics/shader.h"
#include "proc_world/core/graphics/texture.h"
#include "proc_world/core/input/input_handler.h"
#include "proc_world/core/physics/physics_world.h"
#include "proc_world/core/utils/handle.h"
#include "proc_world/core/utils/resource_store.h"
#include "proc_world/core/utils/result.h"

#include <unordered_map>
#include <string>

namespace proc_world::game_system {

/// @struct ResizeRequest
/// @brief Stores information about a pending window resize request.
struct ResizeRequest {
  bool pending = false; ///< True if a resize is requested.
  int width = 0;        ///< Requested window width.
  int height = 0;       ///< Requested window height.
};

/// @class RenderSystem
/// @brief Manages the overall game and rendering system, including resource stores.
class GameSystem {
public:
  utils::ResourceStore<graphics::Texture> textureStore;               ///< Texture store.
  utils::ResourceStore<graphics::Shader> shaderStore;                 ///< Shader program store.
  utils::ResourceStore<graphics::Material> materialStore;             ///< Material store.
  utils::ResourceStore<graphics::Mesh> meshStore;                     ///< Mesh store.
  std::optional<std::unique_ptr<input::InputHandler>> inputHandler;   ///< Input handler.
  std::optional<std::unique_ptr<physics::PhysicsWorld>> physicsWorld; ///< Physics world.
  float elapsedTime = 0.0f;                                            ///< Total elapsed time since initialization.

  /// @brief Constructor.
  GameSystem() = default;

  /// @brief Destructor - cleans up GL resources while context is still active.
  ~GameSystem();

  /// @brief Initializes the graphics system.
  /// @param width Width of the window.
  /// @param height Height of the window.
  /// @param title Title of the window.
  /// @param postProcess Whether to enable post-processing.
  /// @return Result indicating success or failure of the initialization.
  utils::Result<void> init(uint32_t width,
                           uint32_t height,
                           std::string_view title,
                           bool postProcess = false,
                           bool physics = false);

  /// @brief Sets the input handler for processing input events.
  /// @param handler The input handler to set.
  void setInputHandler(input::InputHandler &&handler);

  /// @brief Stores a shader handle by its name.
  /// @param name The name of the shader.
  /// @param handle The handle to the shader.
  void setShaderHandle(std::string_view name, utils::Handle<graphics::Shader> handle);

  /// @brief Gets a shader handle by its name.
  /// @param name The name of the shader to retrieve.
  /// @return Result containing the shader handle or an error if not found.
  utils::Result<utils::Handle<graphics::Shader>> getShaderHandle(std::string_view name);

  /// @brief Performs a full frame pass.
  ///
  /// Performs the following:
  ///  1. Event polling.
  ///  2. Screen resize handling.
  ///  3. Input processing.
  ///  4. Scene preparation.
  ///  5. Mesh rendering.
  ///  6. Post-processing if enabled.
  ///  7. Buffer swapping.
  ///
  /// @return Result indicating success or failure of the frame pass.
  utils::Result<void> framePass(game_objects::Scene &scene);

  utils::Result<void> physicsPass(game_objects::Scene &scene);

  utils::Result<void> genericComponentPass(game_objects::Scene &scene);

  /// @brief Returns whether the window should close.
  /// @return True if the window should close, false otherwise.
  inline bool shouldClose() {
    return graphics.shouldClose();
  }

private:
  graphics::Graphics graphics;           ///< Graphics context.
  graphics::PostProcessor postProcessor; ///< Post-processing system.
  float lastTime = 0.0f;                 ///< Time of the last frame.
  float deltaTime = 0.0f;                ///< Time difference between the last two frames.
  ResizeRequest resizeRequest;           ///< Pending resize request.
  std::unordered_map<std::string, utils::Handle<graphics::Shader>> shaderHandleMap; ///< Mapping of shader names to handles.

  /// @brief Utility to resize a framebuffer object (FBO) and associated textures.
  /// @param width New width.
  /// @param height New height.
  /// @param postProcessor The post-processor containing the FBO and textures to resize.
  /// @return Result indicating success or failure of the resize operation.
  utils::Result<void> resizePostProcessor(uint32_t width,
                                          uint32_t height,
                                          graphics::PostProcessor &postProcessor);

  /// @brief GLFW framebuffer size callback.
  /// @param window The GLFW window.
  /// @param width New width of the framebuffer.
  /// @param height New height of the framebuffer.
  static void framebufferSizeCallback(GLFWwindow *window, int width, int height);

  /// @brief Registers the framebuffer size callback with the graphics window.
  /// @param graphics The graphics context.
  /// @param renderSystem Pointer to the RenderSystem instance.
  /// @param callback The callback function to register.
  utils::Result<void> registerFramebufferResizeHandler(graphics::Graphics &graphics,
                                                       GameSystem *renderSystem,
                                                       GLFWframebuffersizefun callback);

  /// @brief Draws the mesh associated with the given game object.
  /// @param gameObject The game object whose mesh is to be drawn.
  /// @param cameraGameObject The GameObject that owns the camera component.
  /// @param scene The scene containing light sources.
  /// @return Result indicating success or failure of the draw operation.
  utils::Result<void> drawGameObject(const game_objects::GameObject &gameObject,
                                     game_objects::GameObject &cameraGameObject,
                                     game_objects::Scene &scene);

  /// @brief Binds light data to a shader for rendering.
  /// @param shader Shader to bind light data to.
  /// @param scene Scene containing light sources.
  /// @param cameraGameObject Camera game object for view position.
  /// @return Result indicating success or failure of the operation.
  utils::Result<void> bindLightsToShader(graphics::Shader &shader,
                                         game_objects::Scene &scene,
                                         game_objects::GameObject &cameraGameObject);

  /// @brief Draws the post-processed scene to the default framebuffer.
  /// @param postProcessor Post-processor containing the post-process material, mesh and frame
  ///        buffer.
  /// @return Result indicating success or failure of the post-process draw operation.
  utils::Result<void> drawPostProcess(graphics::PostProcessor &postProcessor);

  /// @brief Creates a screen-aligned quad mesh.
  /// @return Result containing the created mesh.
  utils::Result<graphics::Mesh> createScreenQuad();

  /// @brief Sets up post-processing framebuffer object (FBO).
  /// @param width Width of the FBO.
  /// @param height Height of the FBO.
  /// @return Result containing the created FBO ID.
  utils::Result<uint32_t> createPostProcessFbo(uint32_t width, uint32_t height);

  /// @brief Binds all textures of a material to the shader.
  /// @param material Material whose textures are to be bound.
  /// @param shader Shader to bind the textures to.
  /// @return Result indicating success or failure of the texture binding operation.
  utils::Result<void> bindMaterialTextures(const graphics::Material &material, const graphics::Shader &shader);
};

} // namespace proc_world::game_system
