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

  auto litShader = graphics::ShaderFactory::createShaderFromFiles(
                       "lit",
                       "assets/shaders/lit.vert",
                       "assets/shaders/lit.frag")
                       .unwrap();
  auto litShaderHandle = gameSystem.setDefaultShader(std::move(litShader));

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
    camera->transform.rotation = yawRotation * camera->transform.rotation * pitchRotation;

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
    float vertical = inputHandler->getAxisValue("Vertical").unwrap();
    float horizontal = inputHandler->getAxisValue("Horizontal").unwrap();
    glm::vec3 forward = camera->transform.forward();
    glm::vec3 right = camera->transform.right();

    game_objects::RigidBody *rigidBody = gameObject.getComponent<game_objects::RigidBody>();
    auto btRigidBody = (*gameSystem.physicsWorld)->getPhysicsObject(rigidBody->internalObject).unwrap()->rigidBody;
    btVector3 velocity = btRigidBody->getLinearVelocity();
    velocity.setX(forward.x * vertical * moveSpeed + right.x * horizontal * walkSpeed);
    velocity.setY(velocity.getY());
    velocity.setZ(forward.z * vertical * moveSpeed + right.z * horizontal * walkSpeed);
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

  while (!gameSystem.shouldClose()) {
    gameSystem.framePass(scene).unwrap();
    gameSystem.physicsPass(scene).unwrap();
    gameSystem.genericComponentPass(scene).unwrap();
  }

  return 0;
}
