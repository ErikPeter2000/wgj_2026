#include <glm/gtc/quaternion.hpp>
#include <stdint.h>

#include "proc_world/core/game_objects/game_object_factory.h"
#include "proc_world/core/game_objects/generic_component.h"
#include "proc_world/core/game_objects/light.h"
#include "proc_world/core/game_objects/rigid_body.h"
#include "proc_world/core/game_system/game_system.h"
#include "proc_world/core/game_system/gltf_loader.h"
#include "proc_world/core/graphics/shader_factory.h"
#include "proc_world/core/input/input_handler_factory.h"
#include "proc_world/core/physics/physics_factory.h"

using namespace proc_world;

int main() {
  game_system::GameSystem gameSystem;
  gameSystem.init(800, 600, "DevAppWindow", false, true).unwrap();

  input::InputHandler inputHandler = input::InputHandlerFactory::createDefaultInputHandler();
  gameSystem.setInputHandler(std::move(inputHandler));

  // Create and load both shaders
  auto litShader = graphics::ShaderFactory::createShaderFromFiles(
                       "lit",
                       "assets/shaders/lit.vert",
                       "assets/shaders/lit.frag")
                       .unwrap();
  auto litShaderHandle = gameSystem.shaderStore.add(std::move(litShader));
  gameSystem.setShaderHandle("lit", litShaderHandle);

  auto litTriplanarShader = graphics::ShaderFactory::createShaderFromFiles(
                                "lit_triplanar",
                                "assets/shaders/lit_triplanar.vert",
                                "assets/shaders/lit_triplanar.frag")
                                .unwrap();
  auto litTriplanarShaderHandle = gameSystem.shaderStore.add(std::move(litTriplanarShader));
  gameSystem.setShaderHandle("lit_triplanar", litTriplanarShaderHandle);

  auto scene = game_system::GltfLoader::loadFromGltfBinary("assets/models/proc_world.glb", gameSystem).unwrap();
  auto *scenePtr = &scene;

  auto cameraObject = game_objects::GameObjectFactory::createCameraGameObject(
                          "MainCamera",
                          glm::vec3(0.0f, 1.0f, 0.0f),
                          glm::vec3(0.0f, 0.0f, -1.0f),
                          80.0f,
                          800.0f / 600.0f,
                          0.1f,
                          100.0f)
                          .unwrap();
  auto cameraBehaviour = [=](game_system::GameSystem &gameSystem, game_objects::GameObject &_) -> utils::Result<void> {
    auto cameraResult = scenePtr->getActiveCamera();
    if (cameraResult.hasError()) {
      return utils::Result<void>(cameraResult.error());
    }
    auto camera = cameraResult.value();
    auto inputHandler = gameSystem.inputHandler->get();

    float sensitivity = 1.0f;
    float yaw = -inputHandler->getAxisRawValue("LookHorizontal").unwrap() * sensitivity;
    float pitch = -inputHandler->getAxisRawValue("LookVertical").unwrap() * sensitivity;

    glm::quat yawRotation = glm::angleAxis(glm::radians(yaw), glm::vec3(0.0f, 1.0f, 0.0f));
    glm::quat pitchRotation = glm::angleAxis(glm::radians(pitch), glm::vec3(1.0f, 0.0f, 0.0f));
    camera->transform.rotation = glm::normalize(yawRotation * camera->transform.rotation * pitchRotation);

    // Add camera sway (in degrees)
    float swayAmount = 0.005f; // degrees
    float swaySpeed = 2.0f;
    float verticalSway = std::sin(gameSystem.elapsedTime * swaySpeed) * swayAmount;
    float horizontalSway = std::cos(gameSystem.elapsedTime * swaySpeed * 0.7f) * swayAmount * 0.5f;
    glm::quat swayRotation = glm::angleAxis(glm::radians(verticalSway), glm::vec3(1.0f, 0.0f, 0.0f)) *
                             glm::angleAxis(glm::radians(horizontalSway), glm::vec3(0.0f, 0.0f, 1.0f));
    camera->transform.rotation = camera->transform.rotation * swayRotation;

    return utils::Result<void>();
  };
  cameraObject.addComponent<game_objects::GenericComponent>(cameraBehaviour).unwrap();
  auto cameraIndex = scene.addGameObject(std::move(cameraObject)).unwrap();

  auto playerBody = game_objects::GameObjectFactory::createEmptyGameObject("PlayerBody", glm::vec3(0.0f, 1.0f, 0.0f)).unwrap();
  auto playerBodyBehaviour = [=](game_system::GameSystem &gameSystem, game_objects::GameObject &gameObject) -> utils::Result<void> {
    auto camera = scenePtr->getActiveCamera().unwrap();

    float walkSpeed = 1.5f;
    float runSpeed = 3.0f;
    auto inputHandler = gameSystem.inputHandler->get();
    float sprintValue = inputHandler->getAxisValue("Run").unwrap();
    float moveSpeed = walkSpeed + (runSpeed - walkSpeed) * sprintValue;
    float vertical = glm::clamp(inputHandler->getAxisValue("Vertical").unwrap(), -1.0f, 1.0f);
    float horizontal = glm::clamp(inputHandler->getAxisValue("Horizontal").unwrap(), -1.0f, 1.0f);
    glm::vec3 forward = camera->transform.forward();
    glm::vec3 right = camera->transform.right();

    game_objects::RigidBody *rigidBody = gameObject.getComponent<game_objects::RigidBody>();
    auto btRigidBody = (*gameSystem.physicsWorld)->getPhysicsObject(rigidBody->internalObject).unwrap()->rigidBody;

    // Prevent sleeping
    btRigidBody->activate(true);

    btVector3 velocity = btRigidBody->getLinearVelocity();
    velocity.setX(forward.x * vertical * moveSpeed + right.x * horizontal * moveSpeed);
    velocity.setY(velocity.getY());
    velocity.setZ(forward.z * vertical * moveSpeed + right.z * horizontal * moveSpeed);
    btRigidBody->setLinearVelocity(velocity);

    camera->transform.position = gameObject.transform.position + glm::vec3(0.0f, 0.5f, 0.0f);

    return utils::Result<void>();
  };
  playerBody.addComponent<game_objects::GenericComponent>(playerBodyBehaviour).unwrap();
  physics::PhysicsObject capsulePhysics = physics::PhysicsFactory::createCapsulePhysicsObject(0.5f, 1.0f, 1.0f, playerBody.transform).unwrap();
  capsulePhysics.setAngularFactor(0.0f, 0.0f, 0.0f);
  auto capsulePhysicsHandle = (*gameSystem.physicsWorld)->addPhysicsObject(std::move(capsulePhysics)).unwrap();
  playerBody.addComponent<game_objects::RigidBody>(std::move(capsulePhysicsHandle)).unwrap();
  auto playerBodyIndex = scene.addGameObject(std::move(playerBody)).unwrap();

  auto torchObject = game_objects::GameObject("Torch");
  torchObject.addComponent<game_objects::Light>(
                 game_objects::Light::Type::Spot,
                 glm::vec3(1.0f, 1.0f, 0.9f),
                 2.0f,  // Intensity
                 30.0f, // Range
                 17.5f, // Inner angle
                 45.5f  // Outer angle
                 )
      .unwrap();
  auto torchBehaviour = [=](game_system::GameSystem &gameSystem, game_objects::GameObject &gameObject) -> utils::Result<void> {
    auto cameraResult = scenePtr->getActiveCamera();
    if (cameraResult.hasError()) {
      return utils::Result<void>(cameraResult.error());
    }
    auto camera = cameraResult.value();

    gameObject.transform.position = camera->transform.position;
    gameObject.transform.rotation = glm::slerp(gameObject.transform.rotation, camera->transform.rotation, 0.3f);

    return utils::Result<void>();
  };
  torchObject.addComponent<game_objects::GenericComponent>(torchBehaviour).unwrap();
  auto torchIndex = scene.addGameObject(std::move(torchObject)).unwrap();

  bool *hasKey = new bool(false);
  auto *keyObject = scene.getGameObjectByName("key");
  auto *keyLight = scene.getGameObjectByName("key_light");
  auto *playerObject = scene.getGameObjectByName("PlayerBody");
  auto keyBehaviour = [=](game_system::GameSystem &gameSystem, game_objects::GameObject &gameObject) -> utils::Result<void> {
    if (*hasKey) {
      gameObject.setActive(false);
      keyLight->setActive(false);
    }

    float distanceThreshold = 2.0f;
    auto keyPosition = gameObject.transform.position;
    auto playerPosition = playerObject->transform.position;
    float distance = glm::distance(keyPosition, playerPosition);
    if (distance < distanceThreshold) {
      *hasKey = true;
    }

    return utils::Result<void>();
  };
  keyObject->addComponent<game_objects::GenericComponent>(keyBehaviour).unwrap();

  auto *doorClosed = scene.getGameObjectByName("exit_door_closed");
  auto *doorOpen = scene.getGameObjectByName("exit_door_open");
  auto doorBehaviour = [=](game_system::GameSystem &gameSystem, game_objects::GameObject &gameObject) -> utils::Result<void> {
    if (!*hasKey) {
      return utils::Result<void>();
    }

    float distanceThreshold = 2.0f;
    auto keyPosition = gameObject.transform.position;
    auto playerPosition = playerObject->transform.position;
    float distance = glm::distance(keyPosition, playerPosition);
    if (distance < distanceThreshold && *hasKey) {
      doorClosed->setActive(false);
      doorOpen->setActive(true);
      // deactivate RigidBody to allow player to pass through
      if (auto rigidBody = gameObject.getComponent<game_objects::RigidBody>()) {
        auto physicsWorld = gameSystem.physicsWorld->get();
        physicsWorld->setPhysicsObjectActive(rigidBody->internalObject, false).unwrap();
      }
    }

    return utils::Result<void>();
  };
  doorClosed->addComponent<game_objects::GenericComponent>(doorBehaviour).unwrap();

  while (!gameSystem.shouldClose()) {
    gameSystem.framePass(scene).unwrap();
    gameSystem.physicsPass(scene).unwrap();
    gameSystem.genericComponentPass(scene).unwrap();
  }

  return 0;
}
