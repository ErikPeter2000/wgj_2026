#include "proc_world/core/game_objects/game_object_factory.h"
#include "proc_world/core/game_objects/scene.h"
#include "proc_world/core/graphics/mesh_factory.h"
#include "proc_world/core/graphics/render_system.h"
#include "proc_world/core/graphics/shader_factory.h"

using namespace proc_world;

int main() {
  graphics::RenderSystem renderSystem;

  renderSystem.init(800, 600, "DevAppWindow", false).unwrap();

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

  auto mesh = graphics::MeshFactory::createCubeMesh().unwrap();
  auto meshHandle = renderSystem.meshStore.add(std::move(mesh));

  auto scene = game_objects::Scene();
  auto gameObject = game_objects::GameObjectFactory::createMeshGameObject(
                        "Cube",
                        glm::vec3(0.0f, 0.0f, 0.0f),
                        meshHandle,
                        materialHandle)
                        .unwrap();

  auto cameraObject = game_objects::GameObjectFactory::createCameraGameObject(
                          "MainCamera",
                          glm::vec3(2.0f, 2.0f, 2.0f),
                          glm::vec3(-1.0f, -1.0f, -1.0f),
                          60.0f,
                          800.0f / 600.0f,
                          0.1f,
                          100.0f)
                          .unwrap();

  scene.gameObjects.push_back(std::move(gameObject));
  scene.gameObjects.push_back(std::move(cameraObject));
  scene.setCameraIndex(scene.gameObjects.size() - 1).unwrap();

  while (!renderSystem.shouldClose()) {
    renderSystem.framePass(scene).unwrap();
  }

  return 0;
}
