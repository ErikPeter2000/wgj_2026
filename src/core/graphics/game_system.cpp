#include "proc_world/core/game_system/game_system.h"

#include <glad/glad.h>
#include <variant>

#include "proc_world/core/game_objects/camera.h"
#include "proc_world/core/game_objects/component.h"
#include "proc_world/core/game_objects/game_object.h"
#include "proc_world/core/game_objects/generic_component.h"
#include "proc_world/core/game_objects/light.h"
#include "proc_world/core/game_objects/mesh_renderer.h"
#include "proc_world/core/game_objects/rigid_body.h"
#include "proc_world/core/graphics/graphics_factory.h"
#include "proc_world/core/graphics/material.h"
#include "proc_world/core/graphics/mesh_factory.h"
#include "proc_world/core/graphics/shader_factory.h"
#include "proc_world/core/graphics/texture_factory.h"

const char *POST_PROCESS_SHADER_NAME = "post_process_shader";
const char *POST_PROCESS_VERTEX_SHADER_PATH = "assets/shaders/post_process.vert";
const char *POST_PROCESS_FRAGMENT_SHADER_PATH = "assets/shaders/post_process.frag";
const char *POST_PROCESS_COLOR_TEXTURE_NAME = "colorTexture";
const char *POST_PROCESS_DEPTH_TEXTURE_NAME = "depthTexture";
const char *MODEL_MATRIX_UNIFORM_NAME = "model";
const char *VIEW_MATRIX_UNIFORM_NAME = "view";
const char *PROJECTION_MATRIX_UNIFORM_NAME = "projection";
const char *NUM_LIGHTS_UNIFORM_NAME = "numLights";
const char *LIGHTS_POSITION_UNIFORM_NAME = "lights[0].position";
const char *LIGHTS_COLOR_UNIFORM_NAME = "lights[0].color";
const char *LIGHTS_INTENSITY_UNIFORM_NAME = "lights[0].intensity";
const char *VIEW_POS_UNIFORM_NAME = "viewPos";
const size_t MAX_LIGHTS = 16;
const Color CLEAR_COLOR = {0.1f, 0.1f, 0.1f, 1.0f};

using namespace proc_world;
using namespace proc_world::game_system;

GameSystem::~GameSystem() {
  // Clean up post-processor FBO
  if (postProcessor.enabled && postProcessor.postProcessFbo != 0) {
    glDeleteFramebuffers(1, &postProcessor.postProcessFbo);
  }
  postProcessor.enabled = false;

  // Clear resource stores in order of dependencies
  meshStore = utils::ResourceStore<graphics::Mesh>();
  materialStore = utils::ResourceStore<graphics::Material>();
  shaderStore = utils::ResourceStore<graphics::Shader>();
  textureStore = utils::ResourceStore<graphics::Texture>();
}

utils::Result<void> GameSystem::init(uint32_t width,
                                     uint32_t height,
                                     std::string_view title,
                                     bool postProcess,
                                     bool physics) {
  // Create graphics context
  auto graphicsResult = graphics::GraphicsFactory::createGraphics(width, height, title);
  if (graphicsResult.hasError()) {
    return utils::Result<void>(graphicsResult.error());
  }
  graphics = graphicsResult.value();

  if (postProcess) {
    // Create post-process FBO
    auto fboResult = createPostProcessFbo(width, height);
    PROPAGATE_ERROR(fboResult);
    uint32_t postProcessFbo = fboResult.value();

    // Create and bind a color texture for the post-process FBO
    auto colorTextureResult = graphics::TextureFactory::createEmptyTexture(width, height, graphics::TextureType::RGB, POST_PROCESS_COLOR_TEXTURE_NAME);
    PROPAGATE_ERROR(colorTextureResult);
    graphics::Texture colorTexture = colorTextureResult.value();
    glBindTexture(GL_TEXTURE_2D, colorTexture.id);
    glBindFramebuffer(GL_FRAMEBUFFER, postProcessFbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, colorTexture.id, 0);

    // Create and bind a depth texture for the post-process FBO
    auto depthTextureResult = graphics::TextureFactory::createEmptyTexture(width, height, graphics::TextureType::DEPTH, POST_PROCESS_DEPTH_TEXTURE_NAME);
    PROPAGATE_ERROR(depthTextureResult);
    graphics::Texture depthTexture = depthTextureResult.value();
    glBindTexture(GL_TEXTURE_2D, depthTexture.id);
    glBindFramebuffer(GL_FRAMEBUFFER, postProcessFbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthTexture.id, 0);

    // Store the textures
    auto colorTextureHandle = textureStore.add(std::move(colorTexture));
    auto depthTextureHandle = textureStore.add(std::move(depthTexture));

    // Create post-process shader
    auto shaderResult = graphics::ShaderFactory::createShaderFromFiles(
        POST_PROCESS_SHADER_NAME,
        POST_PROCESS_VERTEX_SHADER_PATH,
        POST_PROCESS_FRAGMENT_SHADER_PATH);
    PROPAGATE_ERROR_REF(shaderResult);
    auto shaderHandle = shaderStore.add(shaderResult.value());

    // Create screen quad mesh
    auto screenQuadResult = createScreenQuad();
    if (screenQuadResult.hasError()) {
      return utils::Result<void>(screenQuadResult.error());
    }

    // Add material and mesh to stores
    auto postProcessMaterial = materialStore.add({
        .shader = shaderHandle,
        .textures = {colorTextureHandle, depthTextureHandle},
        .uniformValues = {},
    });
    auto postProcessMesh = meshStore.add(screenQuadResult.value());

    // Set up post-processor
    postProcessor.enabled = true;
    postProcessor.postProcessFbo = postProcessFbo;
    postProcessor.postProcessMaterial = postProcessMaterial;
    postProcessor.postProcessMesh = postProcessMesh;
  }

  // Set framebuffer resize callback
  PROPAGATE_ERROR(registerFramebufferResizeHandler(graphics, this, framebufferSizeCallback));

  // Initialize physics world
  if (physics) {
    physicsWorld = std::make_unique<physics::PhysicsWorld>();
  }

  return utils::Result<void>();
}

void GameSystem::setInputHandler(input::InputHandler &&handler) {
  inputHandler = std::make_unique<input::InputHandler>(std::move(handler));
}

void GameSystem::setShaderHandle(std::string_view name, utils::Handle<graphics::Shader> handle) {
  shaderHandleMap[std::string(name)] = handle;
}

utils::Result<utils::Handle<graphics::Shader>> GameSystem::getShaderHandle(std::string_view name) {
  auto it = shaderHandleMap.find(std::string(name));
  if (it != shaderHandleMap.end()) {
    return utils::Result<utils::Handle<graphics::Shader>>(it->second);
  }
  return utils::Result<utils::Handle<graphics::Shader>>("Shader '" + std::string(name) + "' not found.");
}

utils::Result<void> GameSystem::framePass(game_objects::Scene &scene) {
  // Update time
  float currentTime = graphics.getTime();
  deltaTime = currentTime - lastTime;
  lastTime = currentTime;
  elapsedTime = currentTime;

  // Poll events
  PROPAGATE_ERROR(graphics.pollEvents());

  // Handle resize if pending
  if (resizeRequest.pending) {
    PROPAGATE_ERROR(graphics.setSize(resizeRequest.width, resizeRequest.height));

    // Resize post-processor FBO and textures
    if (postProcessor.enabled) {
      PROPAGATE_ERROR(resizePostProcessor(static_cast<uint32_t>(resizeRequest.width), static_cast<uint32_t>(resizeRequest.height), postProcessor));
    }

    // Update camera aspect ratios
    for (auto *gameObject : scene.getGameObjectsWithComponent<game_objects::Camera>()) {
      if (auto camera = gameObject->getComponent<game_objects::Camera>()) {
        if (resizeRequest.height > 0) {
          camera->aspectRatio = static_cast<float>(resizeRequest.width) / static_cast<float>(resizeRequest.height);
        }
      }
    }

    // Acknowledge resize request
    resizeRequest.pending = false;
  }

  // Process input
  if (inputHandler) {
    input::InputResponse inputResponse;
    PROPAGATE_ERROR(graphics.processInput(inputResponse));
    (*inputHandler)->update(deltaTime, inputResponse);
  }

  if (postProcessor.enabled) {
    // Prepare post-process FBO for rendering
    PROPAGATE_ERROR(graphics.preparePass(postProcessor.postProcessFbo, CLEAR_COLOR));
  } else {
    // Prepare default framebuffer for rendering
    PROPAGATE_ERROR(graphics.preparePass(0, CLEAR_COLOR));
  }

  // Get camera component
  auto cameraResult = scene.getActiveCamera();
  PROPAGATE_ERROR_REF(cameraResult);
  auto cameraGameObject = cameraResult.value();

  // Render gameObjects
  for (auto &gameObject : scene) {
    PROPAGATE_ERROR(drawGameObject(*gameObject, *cameraGameObject, scene));
  }

  if (postProcessor.enabled) {
    // Render post-processing
    PROPAGATE_ERROR(drawPostProcess(postProcessor));
  }

  // Swap buffers
  PROPAGATE_ERROR(graphics.swapBuffers());

  return utils::Result<void>();
}

utils::Result<void> GameSystem::physicsPass(game_objects::Scene &scene) {
  if (physicsWorld) {
    PROPAGATE_ERROR((*physicsWorld)->update(deltaTime));

    // Update game object transforms from physics simulation
    for (auto *gameObject : scene.getGameObjectsWithComponent<game_objects::RigidBody>()) {
      // Skip if game object is not active
      if (!gameObject->isActive()) {
        continue;
      }
      if (auto rigidBody = gameObject->getComponent<game_objects::RigidBody>()) {
        PROPAGATE_ERROR(rigidBody->updateFromPhysics(**physicsWorld));
      }
    }
  }
  return utils::Result<void>();
}

utils::Result<void> GameSystem::genericComponentPass(game_objects::Scene &scene) {
  for (auto *gameObject : scene.getGameObjectsWithComponent<game_objects::GenericComponent>()) {
    // Skip if game object is not active
    if (!gameObject->isActive()) {
      continue;
    }
    if (auto genericComponent = gameObject->getComponent<game_objects::GenericComponent>()) {
      PROPAGATE_ERROR(genericComponent->execute(*this));
    }
  }
  return utils::Result<void>();
}

utils::Result<void> GameSystem::resizePostProcessor(uint32_t width, uint32_t height, graphics::PostProcessor &postProcessor) {
  // Get post-process material
  auto materialResult = materialStore.get(postProcessor.postProcessMaterial);
  PROPAGATE_ERROR(materialResult);
  auto material = materialResult.value();

  // Resize all textures
  for (const utils::Handle<graphics::Texture> &textureHandle : material->textures) {
    // Get texture
    auto textureResult = textureStore.get(textureHandle);
    PROPAGATE_ERROR(textureResult);
    auto texture = textureResult.value();

    // Resize texture
    PROPAGATE_ERROR(graphics::TextureFactory::resizeTexture(*texture, width, height));
  }

  return utils::Result<void>();
}

void GameSystem::framebufferSizeCallback(GLFWwindow *window, int width, int height) {
  // Retrieve RenderSystem instance from window user pointer
  GameSystem *renderSystem = static_cast<GameSystem *>(glfwGetWindowUserPointer(window));
  if (renderSystem) {
    // Set resize request
    renderSystem->resizeRequest.pending = true;
    renderSystem->resizeRequest.width = width;
    renderSystem->resizeRequest.height = height;
  }
}

utils::Result<void> GameSystem::registerFramebufferResizeHandler(graphics::Graphics &graphics, GameSystem *renderSystem, GLFWframebuffersizefun callback) {
  PROPAGATE_ERROR(graphics.setUserPointer(renderSystem));
  return graphics.registerFramebufferSizeCallback(callback);
}

utils::Result<void> GameSystem::drawGameObject(const game_objects::GameObject &gameObject, game_objects::GameObject &cameraGameObject, game_objects::Scene &scene) {
  // Skip if game object is not active
  if (!gameObject.isActive()) {
    return utils::Result<void>();
  }

  // Get MeshRenderer component
  auto meshRenderer = gameObject.getComponent<game_objects::MeshRenderer>();
  if (!meshRenderer) {
    return utils::Result<void>(); // No MeshRenderer component, nothing to draw
  }

  // Get Camera component
  auto camera = cameraGameObject.getComponent<game_objects::Camera>();
  if (!camera) {
    return utils::Result<void>(std::format("Camera component not found on camera game object '{}'", cameraGameObject.name));
  }

  // Retrieve material
  auto materialResult = materialStore.get(meshRenderer->material);
  PROPAGATE_ERROR(materialResult);
  auto material = materialResult.value();

  // Set and bind shader program
  auto shaderResult = shaderStore.get(material->shader);
  PROPAGATE_ERROR(shaderResult);
  auto shader = shaderResult.value();
  PROPAGATE_ERROR(shader->bind());

  // Set render uniforms.
  auto modelMatrix = gameObject.transform.getModelMatrix();
  PROPAGATE_ERROR(shader->setUniform(MODEL_MATRIX_UNIFORM_NAME, modelMatrix));
  auto viewMatrixResult = camera->getViewMatrix();
  PROPAGATE_ERROR(viewMatrixResult);
  auto viewMatrix = viewMatrixResult.value();
  PROPAGATE_ERROR(shader->setUniform(VIEW_MATRIX_UNIFORM_NAME, viewMatrix));
  auto projectionMatrix = camera->getProjectionMatrix();
  PROPAGATE_ERROR(shader->setUniform(PROJECTION_MATRIX_UNIFORM_NAME, projectionMatrix));

  // Bind lights to shader
  PROPAGATE_ERROR(bindLightsToShader(*shader, scene, cameraGameObject));

  // Set material uniforms
  for (const auto &[name, value] : material->uniformValues) {
    auto result = std::visit([&](const auto &v) -> utils::Result<void> {
      return shader->setUniform(name, v);
    },
                             value);
    PROPAGATE_ERROR(result);
  }

  // Bind textures
  PROPAGATE_ERROR(bindMaterialTextures(*material, *shader));

  // Draw meshes
  for (const auto &meshHandle : meshRenderer->meshes) {
    auto meshResult = meshStore.get(meshHandle);
    PROPAGATE_ERROR(meshResult);
    auto mesh = meshResult.value();
    PROPAGATE_ERROR(mesh->draw());
  }

  // Check for GL errors
  GLenum err;
  while ((err = glGetError()) != GL_NO_ERROR) {
    return utils::Result<void>(std::format("OpenGL error: {}", err));
  }

  return utils::Result<void>();
}

utils::Result<void> GameSystem::drawPostProcess(graphics::PostProcessor &postProcessor) {
  // Prepare default framebuffer for post-processing
  PROPAGATE_ERROR(graphics.preparePass(0, CLEAR_COLOR));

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

utils::Result<graphics::Mesh> GameSystem::createScreenQuad() {
  return graphics::MeshFactory::createQuadMesh();
}

utils::Result<uint32_t> GameSystem::createPostProcessFbo(uint32_t width, uint32_t height) {
  uint32_t fboID;
  glGenFramebuffers(1, &fboID);
  return utils::Result<uint32_t>(fboID);
}

utils::Result<void> GameSystem::bindMaterialTextures(const graphics::Material &material, const graphics::Shader &shader) {
  for (size_t i = 0; i < material.textures.size(); ++i) {
    // Get texture
    auto textureHandle = material.textures[i];
    auto textureResult = textureStore.get(textureHandle);
    PROPAGATE_ERROR(textureResult);
    auto texture = textureResult.value();

    // Bind texture to shader
    PROPAGATE_ERROR(shader.setTexture(i, texture->name, texture->id));
  }
  return utils::Result<void>();
}

utils::Result<void> GameSystem::bindLightsToShader(graphics::Shader &shader, game_objects::Scene &scene, game_objects::GameObject &cameraGameObject) {
  // Get light game objects
  const auto &lightIndices = scene.getLights();
  size_t numLights = std::min(lightIndices.size(), MAX_LIGHTS);

  // Set number of lights
  PROPAGATE_ERROR(shader.setUniform(NUM_LIGHTS_UNIFORM_NAME, static_cast<int>(numLights)));

  // Set view position
  auto cameraComponent = cameraGameObject.getComponent<game_objects::Camera>();
  if (cameraComponent) {
    PROPAGATE_ERROR(shader.setUniform(VIEW_POS_UNIFORM_NAME, cameraGameObject.transform.position));
  }

  for (size_t i = 0; i < numLights; ++i) {
    // Get light game object
    auto lightGameObjectResult = scene.getGameObjectConst(lightIndices[i]);
    PROPAGATE_ERROR(lightGameObjectResult);

    // Get light component
    auto lightGameObject = lightGameObjectResult.value();
    auto lightComponent = lightGameObject->getComponent<game_objects::Light>();
    if (!lightComponent) {
      return utils::Result<void>(std::format("GameObject at index {} does not have a Light component", lightIndices[i]));
    }

    // Prepare uniform names
    std::string posUniformName = std::format("lights[{}].position", i);
    std::string colorUniformName = std::format("lights[{}].color", i);
    std::string intensityUniformName = std::format("lights[{}].intensity", i);
    std::string typeUniformName = std::format("lights[{}].type", i);
    std::string rangeUniformName = std::format("lights[{}].range", i);
    std::string innerAngleUniformName = std::format("lights[{}].innerAngle", i);
    std::string outerAngleUniformName = std::format("lights[{}].outerAngle", i);
    std::string directionUniformName = std::format("lights[{}].direction", i);

    // Set light properties
    PROPAGATE_ERROR(shader.setUniform(posUniformName, lightGameObject->transform.position));
    PROPAGATE_ERROR(shader.setUniform(colorUniformName, lightComponent->color));
    PROPAGATE_ERROR(shader.setUniform(intensityUniformName, lightComponent->intensity));
    PROPAGATE_ERROR(shader.setUniform(typeUniformName, static_cast<int>(lightComponent->type)));
    PROPAGATE_ERROR(shader.setUniform(rangeUniformName, lightComponent->range));
    PROPAGATE_ERROR(shader.setUniform(innerAngleUniformName, glm::cos(glm::radians(lightComponent->innerAngle))));
    PROPAGATE_ERROR(shader.setUniform(outerAngleUniformName, glm::cos(glm::radians(lightComponent->outerAngle))));
    PROPAGATE_ERROR(shader.setUniform(directionUniformName, lightGameObject->transform.forward()));
  }

  return utils::Result<void>();
}
