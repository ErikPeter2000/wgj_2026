#include "proc_world/core/render_system.h"

#include <glad/glad.h>

#include "proc_world/core/graphics_factory.h"
#include "proc_world/core/material.h"
#include "proc_world/core/mesh_factory.h"
#include "proc_world/core/shader_factory.h"

const char *POST_PROCESS_SHADER_NAME = "post_process_shader";
const char *POST_PROCESS_VERTEX_SHADER_PATH = "assets/shaders/post_process.vert";
const char *POST_PROCESS_FRAGMENT_SHADER_PATH = "assets/shaders/post_process.frag";
const char *POST_PROCESS_COLOR_TEXTURE_NAME = "colorTexture";
const char *POST_PROCESS_DEPTH_TEXTURE_NAME = "depthTexture";

using namespace proc_world;
using namespace proc_world::graphics;

utils::Result<void> RenderSystem::init(uint32_t width, uint32_t height, std::string_view title, bool postProcess) {
  if (postProcess) {
    auto graphicsResult = GraphicsFactory::createGraphics(width, height, title);
    if (graphicsResult.hasError()) {
      return utils::Result<void>(graphicsResult.error());
    }

    graphics = std::move(graphicsResult.value());

    // Create post-process FBO
    auto fboResult = createPostProcessFbo(width, height);
    PROPAGATE_ERROR(fboResult);
    uint32_t postProcessFbo = fboResult.value();

    // Create color texture
    auto colorTextureResult = createPostProcessColorTexture(width, height, postProcessFbo);
    PROPAGATE_ERROR(colorTextureResult);
    uint32_t colorTexture = colorTextureResult.value();

    // Create depth texture
    auto depthTextureResult = createPostProcessDepthTexture(width, height, postProcessFbo);
    PROPAGATE_ERROR(depthTextureResult);
    uint32_t depthTexture = depthTextureResult.value();

    // Create texture handles
    auto colorTextureHandle = textureStore.add(Texture{colorTexture, 3, {width, height}, POST_PROCESS_COLOR_TEXTURE_NAME});
    auto depthTextureHandle = textureStore.add(Texture{depthTexture, 1, {width, height}, POST_PROCESS_DEPTH_TEXTURE_NAME});

    // Create post-process material
    auto postProcessMaterialResult = createPostProcessMaterial(
        POST_PROCESS_SHADER_NAME,
        POST_PROCESS_VERTEX_SHADER_PATH,
        POST_PROCESS_FRAGMENT_SHADER_PATH,
        colorTextureHandle,
        depthTextureHandle,
        {});
    PROPAGATE_ERROR(postProcessMaterialResult);

    // Create screen quad mesh
    auto screenQuadResult = createScreenQuad();
    if (screenQuadResult.hasError()) {
      return utils::Result<void>(screenQuadResult.error());
    }

    // Add material and mesh to stores
    auto postProcessMaterial = materialStore.add(postProcessMaterialResult.value());
    auto postProcessMesh = meshStore.add(screenQuadResult.value());

    postProcessor.enabled = true;
    postProcessor.postProcessFbo = postProcessFbo;
    postProcessor.postProcessMaterial = postProcessMaterial;
    postProcessor.postProcessMesh = postProcessMesh;

    // Enable post-processing in graphics
    return utils::Result<void>();
  } else {
    auto graphicsResult = GraphicsFactory::createGraphics(width, height, title);
    if (graphicsResult.hasError()) {
      return utils::Result<void>(graphicsResult.error());
    }

    graphics = std::move(graphicsResult.value());
    return utils::Result<void>();
  }
}

utils::Result<void> RenderSystem::framePass(object_system::Scene &scene) {
  // Poll events
  PROPAGATE_ERROR(graphics.pollEvents());

  // Process input
  PROPAGATE_ERROR(graphics.processInput());

  if (postProcessor.enabled) {
    // Prepare post-process FBO
    PROPAGATE_ERROR(graphics.preparePass(postProcessor.postProcessFbo, 0.1f, 0.1f, 0.1f, 1.0f));
  } else {
    // Prepare default framebuffer
    PROPAGATE_ERROR(graphics.preparePass(0, 0.1f, 0.1f, 0.1f, 1.0f));
  }

  // Render gameObjects
  for (auto &gameObject : scene.gameObjects) {
    PROPAGATE_ERROR(drawGameObject(gameObject));
  }

  if (postProcessor.enabled) {
    // Perform post-processing
    PROPAGATE_ERROR(drawPostProcess(postProcessor));
  }

  // Swap buffers
  PROPAGATE_ERROR(graphics.swapBuffers());

  return utils::Result<void>();
}

utils::Result<void> RenderSystem::drawGameObject(object_system::GameObject &gameObject) {
  // Retrieve mesh and material using handles
  auto meshResult = meshStore.get(gameObject.mesh);
  PROPAGATE_ERROR(meshResult);
  auto mesh = meshResult.value();

  auto materialResult = materialStore.get(gameObject.material);
  PROPAGATE_ERROR(materialResult);
  auto material = materialResult.value();

  // Set shader program
  auto shaderResult = shaderStore.get(material->shader);
  PROPAGATE_ERROR(shaderResult);
  auto shader = shaderResult.value();

  // Bind shader
  PROPAGATE_ERROR(shader->bind());

  // Bind textures
  PROPAGATE_ERROR(bindMaterialTextures(*material, *shader));

  // Draw mesh
  PROPAGATE_ERROR(mesh->draw());

  // Check for GL errors
  GLenum err;
  while ((err = glGetError()) != GL_NO_ERROR) {
    return utils::Result<void>(std::format("OpenGL error: {}", err));
  }

  return utils::Result<void>();
}

utils::Result<void> RenderSystem::drawPostProcess(PostProcessor &postProcessor) {
  // Prepare default framebuffer for post-processing
  PROPAGATE_ERROR(graphics.preparePass(0, 0.0f, 0.0f, 0.0f, 1.0f));

  // Draw post-process quad
  auto postProcessMaterialResult = materialStore.get(postProcessor.postProcessMaterial);
  PROPAGATE_ERROR(postProcessMaterialResult);
  auto postProcessMaterial = postProcessMaterialResult.value();

  auto postProcessMeshResult = meshStore.get(postProcessor.postProcessMesh);
  PROPAGATE_ERROR(postProcessMeshResult);
  auto postProcessMesh = postProcessMeshResult.value();

  // Set shader program
  auto shaderResult = shaderStore.get(postProcessMaterial->shader);
  PROPAGATE_ERROR(shaderResult);
  auto shader = shaderResult.value();

  // Bind shader
  PROPAGATE_ERROR(shader->bind());

  // Bind textures
  PROPAGATE_ERROR(bindMaterialTextures(*postProcessMaterial, *shader));

  // Draw mesh
  PROPAGATE_ERROR(postProcessMesh->draw());

  // Check for GL errors
  GLenum err;
  while ((err = glGetError()) != GL_NO_ERROR) {
    return utils::Result<void>(std::format("OpenGL error during post-processing: {}", err));
  }
  return utils::Result<void>();
}

utils::Result<Mesh> RenderSystem::createScreenQuad() {
  return MeshFactory::createQuadMesh();
}

utils::Result<uint32_t> RenderSystem::createPostProcessFbo(uint32_t width, uint32_t height) {
  uint32_t fboID;
  glGenFramebuffers(1, &fboID);
  glBindFramebuffer(GL_FRAMEBUFFER, fboID);

  glBindFramebuffer(GL_FRAMEBUFFER, 0);

  return utils::Result<uint32_t>(fboID);
}

utils::Result<uint32_t> RenderSystem::createPostProcessColorTexture(uint32_t width, uint32_t height, uint32_t fbo) {
  glBindFramebuffer(GL_FRAMEBUFFER, fbo);

  uint32_t colorTexture;
  glGenTextures(1, &colorTexture);
  glBindTexture(GL_TEXTURE_2D, colorTexture);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glBindTexture(GL_TEXTURE_2D, 0);

  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, colorTexture, 0);

  return utils::Result<uint32_t>(colorTexture);
}

utils::Result<uint32_t> RenderSystem::createPostProcessDepthTexture(uint32_t width, uint32_t height, uint32_t fbo) {
  glBindFramebuffer(GL_FRAMEBUFFER, fbo);

  uint32_t depthTexture;
  glGenTextures(1, &depthTexture);
  glBindTexture(GL_TEXTURE_2D, depthTexture);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, width, height, 0,
               GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthTexture, 0);

  return utils::Result<uint32_t>(depthTexture);
}

utils::Result<Material> RenderSystem::createPostProcessMaterial(std::string_view postProcessShaderName,
                                                                std::string_view vertexShaderPath,
                                                                std::string_view fragmentShaderPath,
                                                                utils::Handle<Texture> colorTexture,
                                                                utils::Handle<Texture> depthTexture,
                                                                const std::vector<MaterialValue> &uniformValues) {
  auto shaderResult = ShaderFactory::createShaderFromFiles(
      postProcessShaderName,
      vertexShaderPath,
      fragmentShaderPath);

  if (shaderResult.hasError()) {
    return utils::Result<Material>(shaderResult.error());
  }

  auto shader = shaderResult.value();

  Material material;
  material.shader = shaderStore.add(std::move(shader));
  material.textures = {colorTexture, depthTexture};
  material.uniformValues = {};

  return std::move(material);
}

utils::Result<void> RenderSystem::bindMaterialTextures(const Material &material, const Shader &shader) {
  for (size_t i = 0; i < material.textures.size(); ++i) {
    auto textureHandle = material.textures[i];
    auto textureResult = textureStore.get(textureHandle);
    PROPAGATE_ERROR(textureResult);
    auto texture = textureResult.value();
    PROPAGATE_ERROR(shader.setTexture(i, texture->name, texture->id));
  }
  return utils::Result<void>();
}
