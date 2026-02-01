#include "proc_world/core/game_objects/game_object.h"
#include "proc_world/core/game_objects/scene.h"
#include "proc_world/core/graphics/mesh_factory.h"
#include "proc_world/core/graphics/render_system.h"
#include "proc_world/core/graphics/shader_factory.h"

using namespace proc_world;

int main() {
  graphics::RenderSystem renderSystem;

  renderSystem.init(800, 600, "DevAppWindow", true).unwrap();

  auto shader = graphics::ShaderFactory::createShaderFromFiles(
                    "debug",
                    "assets/shaders/debug.vert",
                    "assets/shaders/debug.frag")
                    .unwrap();
  auto shaderHandle = renderSystem.shaderStore.add(std::move(shader));

  graphics::Material material = {
      .shader = shaderHandle,
      .textures = {},
      .uniformValues = {},
  };
  auto materialHandle = renderSystem.materialStore.add(std::move(material));

  auto mesh = graphics::MeshFactory::createQuadMesh().unwrap();
  auto meshHandle = renderSystem.meshStore.add(std::move(mesh));

  auto scene = game_objects::Scene();
  game_objects::GameObject quadObject = {
      .mesh = meshHandle,
      .material = materialHandle,
  };

  scene.gameObjects.push_back(std::move(quadObject));

  while (!renderSystem.shouldClose()) {
    renderSystem.framePass(scene).unwrap();
  }

  return 0;
}
