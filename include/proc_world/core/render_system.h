#pragma once

#include "proc_world/core/graphics.h"
#include "proc_world/core/material.h"
#include "proc_world/core/post_processor.h"
#include "proc_world/core/scene.h"
#include "proc_world/core/shader.h"
#include "proc_world/core/texture.h"
#include "proc_world/core/utils/handle.h"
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
  utils::Result<void> init(uint32_t width, uint32_t height, std::string_view title, bool postProcess = false);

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
  Graphics graphics;           ///< Graphics context.
  PostProcessor postProcessor; ///< Post-processing system.

  /// @brief Draws the mesh associated with the given game object.
  /// @param gameObject The game object whose mesh is to be drawn.
  /// @return Result indicating success or failure of the draw operation.
  utils::Result<void> drawGameObject(object_system::GameObject &gameObject);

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

  /// @brief Creates a screen buffer for post-processing.
  /// @param width Width of the color texture.
  /// @param height Height of the color texture.
  /// @param fbo Framebuffer object ID to attach the color texture to.
  /// @return Result containing the created screen buffer ID.
  utils::Result<uint32_t> createPostProcessColorTexture(uint32_t width, uint32_t height, uint32_t fbo);

  /// @brief Creates a depth buffer for post-processing.
  /// @param width Width of the depth texture.
  /// @param height Height of the depth texture.
  /// @param fbo Framebuffer object ID to attach the depth texture to.
  /// @return Result containing the created depth buffer ID.
  utils::Result<uint32_t> createPostProcessDepthTexture(uint32_t width, uint32_t height, uint32_t fbo);

  /// @brief Creates a post-processing material.
  /// @param postProcessShaderName Name of the post-processing shader.
  /// @param vertexShaderPath Path to the vertex shader file.
  /// @param fragmentShaderPath Path to the fragment shader file.
  /// @param colorTexture Handle to the color texture.
  /// @param depthTexture Handle to the depth texture.
  /// @param materialValues Vector of material uniform values.
  /// @return Result containing the created material.
  utils::Result<Material> createPostProcessMaterial(std::string_view postProcessShaderName,
                                                    std::string_view vertexShaderPath,
                                                    std::string_view fragmentShaderPath,
                                                    utils::Handle<Texture> colorTexture,
                                                    utils::Handle<Texture> depthTexture,
                                                    const std::vector<MaterialValue> &materialValues);

  /// @brief Binds all textures of a material to the shader.
  /// @param material The material whose textures are to be bound.
  /// @param shader The shader to bind the textures to.
  /// @return Result indicating success or failure of the texture binding operation.
  utils::Result<void> bindMaterialTextures(const Material &material, const Shader &shader);
};

} // namespace proc_world::graphics
