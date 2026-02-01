#include "proc_world/core/game_object.h"
#include "proc_world/core/mesh_factory.h"
#include "proc_world/core/render_system.h"
#include "proc_world/core/scene.h"
#include "proc_world/core/shader_factory.h"
#include "proc_world/core/utils/result.h"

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

  auto scene = object_system::Scene();
  object_system::GameObject quadObject = {
      .mesh = meshHandle,
      .material = materialHandle,
  };

  scene.gameObjects.push_back(std::move(quadObject));

  while (!renderSystem.shouldClose()) {
    renderSystem.framePass(scene).unwrap();
  }

  return 0;
}
