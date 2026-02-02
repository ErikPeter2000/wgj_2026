#include <stdint.h>

#include "proc_world/core/game_objects/game_object_factory.h"
#include "proc_world/core/game_objects/scene.h"
#include "proc_world/core/graphics/mesh_factory.h"
#include "proc_world/core/graphics/render_system.h"
#include "proc_world/core/graphics/shader_factory.h"
#include "proc_world/core/input/input_handler_factory.h"

using namespace proc_world;

int main() {
  graphics::RenderSystem renderSystem;

  renderSystem.init(800, 600, "DevAppWindow", false).unwrap();

  input::InputHandler inputHandler = input::InputHandlerFactory::createDefaultInputHandler();
  renderSystem.setInputHandler(std::move(inputHandler));

  // Use the new 'lit' shader
  auto litShader = graphics::ShaderFactory::createShaderFromFiles(
                       "lit",
                       "assets/shaders/lit.vert",
                       "assets/shaders/lit.frag")
                       .unwrap();
  auto litShaderHandle = renderSystem.shaderStore.add(std::move(litShader));

  graphics::Material litMaterial = {
      .shader = litShaderHandle,
      .textures = {},
      .uniformValues = {
          {"objectColor", glm::vec3(1.0f, 1.0f, 1.0f)},
          {"ambientStrength", 0.2f},
          {"diffuseStrength", 0.8f},
          {"specularStrength", 0.5f},
          {"shininess", 32.0f},
      },
  };
  auto litMaterialHandle = renderSystem.materialStore.add(std::move(litMaterial));

  auto mesh = graphics::MeshFactory::createCubeMesh().unwrap();
  auto meshHandle = renderSystem.meshStore.add(std::move(mesh));

  auto scene = game_objects::Scene();
  // Cube using lit material
  auto gameObject = game_objects::GameObjectFactory::createMeshGameObject(
                        "Cube",
                        glm::vec3(0.0f, 0.0f, 0.0f),
                        meshHandle,
                        litMaterialHandle)
                        .unwrap();

  // Add two point lights
  auto light1 = game_objects::GameObjectFactory::createLightGameObject(
                    "Light1",
                    glm::vec3(2.0f, 4.0f, 2.0f),
                    glm::vec3(1.0f, 1.0f, 1.0f),
                    1.0f)
                    .unwrap();
  auto light2 = game_objects::GameObjectFactory::createLightGameObject(
                    "Light2",
                    glm::vec3(-2.0f, 4.0f, -2.0f),
                    glm::vec3(1.0f, 1.0f, 1.0f),
                    1.0f)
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

  scene.addGameObject(std::move(gameObject)).unwrap();
  scene.addGameObject(std::move(light1)).unwrap();
  scene.addGameObject(std::move(light2)).unwrap();
  auto cameraIndex = scene.addGameObject(std::move(cameraObject)).unwrap();

  while (!renderSystem.shouldClose()) {
    renderSystem.framePass(scene).unwrap();

    // Update camera rotation based on look inputs
    auto camera = scene.getGameObject(cameraIndex).unwrap();
    auto inputHandler = renderSystem.inputHandler->get();

    float sensitivity = 2.0f;
    float yaw = inputHandler->getAxisRaw("LookHorizontal").unwrap() * sensitivity;
    float pitch = inputHandler->getAxisRaw("LookVertical").unwrap() * sensitivity;

    // Apply yaw rotation around world up axis
    glm::quat yawRotation = glm::angleAxis(glm::radians(yaw), glm::vec3(0.0f, 1.0f, 0.0f));
    glm::quat pitchRotation = glm::angleAxis(glm::radians(pitch), glm::vec3(1.0f, 0.0f, 0.0f));
    camera->transform.rotation = yawRotation * camera->transform.rotation * pitchRotation;

    float moveSpeed = 0.05f;
    float vertical = inputHandler->getAxisRaw("Vertical").unwrap();
    float horizontal = inputHandler->getAxisRaw("Horizontal").unwrap();
    float updown = inputHandler->getAxisRaw("UpDown").unwrap();
    glm::vec3 forward = camera->transform.forward();
    glm::vec3 right = camera->transform.right();
    camera->transform.position += forward * vertical * moveSpeed;
    camera->transform.position += right * horizontal * moveSpeed;
    camera->transform.position += glm::vec3(0.0f, 1.0f, 0.0f) * updown * moveSpeed;
  }

  return 0;
}
