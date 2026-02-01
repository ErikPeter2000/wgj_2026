#include "proc_world/core/render_system.h"

#include <glad/glad.h>

using namespace proc_world;
using namespace proc_world::graphics;

utils::Result<void> RenderSystem::init(int width, int height, std::string_view title) {
  return graphics.init(width, height, title);
}

utils::Result<void> RenderSystem::framePass(object_system::Scene &scene) {
  // Poll events
  PROPAGATE_ERROR(graphics.pollEvents());

  // Process input
  PROPAGATE_ERROR(graphics.processInput());

  // Prepare scene
  PROPAGATE_ERROR(graphics.prepareScenePass());

  // Render gameObjects
  for (auto &gameObject : scene.gameObjects) {
    PROPAGATE_ERROR(drawGameObject(gameObject));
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
  for (const auto &textureHandle : material->textures) {
    auto textureResult = textureStore.get(textureHandle);
    PROPAGATE_ERROR(textureResult);
    auto texture = textureResult.value();
  }

  // Draw mesh
  PROPAGATE_ERROR(mesh->draw());

  // Check for GL errors
  GLenum err;
  while ((err = glGetError()) != GL_NO_ERROR) {
    return utils::Result<void>(std::format("OpenGL error: {}", err));
  }

  return utils::Result<void>();
}
