#include <glm/gtc/quaternion.hpp>
#include <stdint.h>

#include "proc_world/core/game_objects/game_object_factory.h"
#include "proc_world/core/graphics/gltf_loader.h"
#include "proc_world/core/graphics/render_system.h"
#include "proc_world/core/graphics/shader_factory.h"
#include "proc_world/core/input/input_handler_factory.h"

using namespace proc_world;

int main() {
  graphics::RenderSystem renderSystem;
  renderSystem.init(800, 600, "DevAppWindow", false).unwrap();

  input::InputHandler inputHandler = input::InputHandlerFactory::createDefaultInputHandler();
  renderSystem.setInputHandler(std::move(inputHandler));

  auto litShader = graphics::ShaderFactory::createShaderFromFiles(
                       "lit",
                       "assets/shaders/lit.vert",
                       "assets/shaders/lit.frag")
                       .unwrap();
  auto litShaderHandle = renderSystem.setDefaultShader(std::move(litShader));

  auto scene = graphics::GltfLoader::loadFromGltfBinary("assets/models/proc_world.glb", renderSystem).unwrap();

  auto cameraObject = game_objects::GameObjectFactory::createCameraGameObject(
                          "MainCamera",
                          glm::vec3(0.0f, 0.0f, 1.5f),
                          glm::vec3(0.0f, 0.0f, -1.0f),
                          60.0f,
                          800.0f / 600.0f,
                          0.1f,
                          100.0f)
                          .unwrap();
  auto cameraIndex = scene.addGameObject(std::move(cameraObject)).unwrap();

  auto torchObject = game_objects::GameObject("Torch");
  torchObject.addComponent<game_objects::Light>(
                 game_objects::Light::Type::Spot,
                 glm::vec3(1.0f, 1.0f, 0.9f),
                 2.0f,  // Intensity
                 30.0f, // Range
                 12.5f, // Inner angle
                 30.5f  // Outer angle
                 )
      .unwrap();
  auto torchIndex = scene.addGameObject(std::move(torchObject)).unwrap();

  while (!renderSystem.shouldClose()) {
    renderSystem.framePass(scene).unwrap();

    auto camera = scene.getGameObject(cameraIndex).unwrap();
    auto inputHandler = renderSystem.inputHandler->get();

    float sensitivity = 1.0f;
    float yaw = -inputHandler->getAxisRawValue("LookHorizontal").unwrap() * sensitivity;
    float pitch = -inputHandler->getAxisRawValue("LookVertical").unwrap() * sensitivity;

    glm::quat yawRotation = glm::angleAxis(glm::radians(yaw), glm::vec3(0.0f, 1.0f, 0.0f));
    glm::quat pitchRotation = glm::angleAxis(glm::radians(pitch), glm::vec3(1.0f, 0.0f, 0.0f));
    camera->transform.rotation = yawRotation * camera->transform.rotation * pitchRotation;

    float moveSpeed = 0.05f;
    float vertical = inputHandler->getAxisValue("Vertical").unwrap();
    float horizontal = inputHandler->getAxisValue("Horizontal").unwrap();
    float updown = inputHandler->getAxisValue("UpDown").unwrap();
    glm::vec3 forward = camera->transform.forward();
    glm::vec3 right = camera->transform.right();
    camera->transform.position += forward * vertical * moveSpeed;
    camera->transform.position += right * horizontal * moveSpeed;
    camera->transform.position += glm::vec3(0.0f, 1.0f, 0.0f) * updown * moveSpeed;

    auto torch = scene.getGameObject(torchIndex).unwrap();
    torch->transform.position = camera->transform.position;
    // Slerp for smooth tracking, lerp for scale/position (but position is direct here)
    torch->transform.rotation = glm::slerp(torch->transform.rotation, camera->transform.rotation, 0.15f);
  }

  return 0;
}
