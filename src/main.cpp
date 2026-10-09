#include <glm/gtc/quaternion.hpp>
#include <stdint.h>

#include "wgj_2026/core/game_objects/game_object_factory.h"
#include "wgj_2026/core/game_objects/generic_component.h"
#include "wgj_2026/core/game_objects/light.h"
#include "wgj_2026/core/game_objects/rigid_body.h"
#include "wgj_2026/core/game_system/game_system.h"
#include "wgj_2026/core/game_system/gltf_loader.h"
#include "wgj_2026/core/graphics/shader_factory.h"
#include "wgj_2026/core/input/input_handler_factory.h"
#include "wgj_2026/core/physics/physics_factory.h"

using namespace wgj_2026;

int main() {
  game_system::GameSystem gameSystem;
  gameSystem.init(800, 600, "DevAppWindow", false, true).unwrap();

  input::InputHandler inputHandler = input::InputHandlerFactory::createDefaultInputHandler();
  gameSystem.setInputHandler(std::move(inputHandler));

  // Create and load lit shader
  auto litShader = graphics::ShaderFactory::createShaderFromFiles(
                       "lit",
                       "assets/shaders/lit.vert",
                       "assets/shaders/lit.frag")
                       .unwrap();
  auto litShaderHandle = gameSystem.shaderStore.add(std::move(litShader));
  gameSystem.setShaderHandle("lit", litShaderHandle);

  // Create and load triplanar lit shader
  auto litTriplanarShader = graphics::ShaderFactory::createShaderFromFiles(
                                "lit_triplanar",
                                "assets/shaders/lit_triplanar.vert",
                                "assets/shaders/lit_triplanar.frag")
                                .unwrap();
  auto litTriplanarShaderHandle = gameSystem.shaderStore.add(std::move(litTriplanarShader));
  gameSystem.setShaderHandle("lit_triplanar", litTriplanarShaderHandle);

  // Load scene from binary glTF file
  auto scene = game_system::GltfLoader::loadFromGltfBinary("assets/models/wgj_2026.glb", gameSystem).unwrap();
  auto *scenePtr = &scene;

  // Create the camera GameObject
  auto cameraObject = game_objects::GameObjectFactory::createCameraGameObject(
                          "MainCamera",
                          glm::vec3(0.0f, 1.0f, 0.0f),
                          glm::vec3(0.0f, 0.0f, -1.0f),
                          80.0f,
                          800.0f / 600.0f,
                          0.1f,
                          100.0f)
                          .unwrap();

  // Attach a camera controller script to the camera
  auto cameraBehaviour = [=](game_system::GameSystem &gameSystem, game_objects::GameObject &_) -> utils::Result<void> {
    // Get and unpack the active camera
    auto cameraResult = scenePtr->getActiveCamera();
    if (cameraResult.hasError()) {
      return utils::Result<void>(cameraResult.error());
    }
    auto camera = cameraResult.value();

    // Get the input handler
    auto inputHandler = gameSystem.inputHandler->get();

    // Get input axes
    float sensitivity = 1.0f;
    float yaw = -inputHandler->getAxisRawValue("LookHorizontal").unwrap() * sensitivity;
    float pitch = -inputHandler->getAxisRawValue("LookVertical").unwrap() * sensitivity;

    // Create rotation quaternions based on the input axes
    glm::quat yawRotation = glm::angleAxis(glm::radians(yaw), glm::vec3(0.0f, 1.0f, 0.0f));
    glm::quat pitchRotation = glm::angleAxis(glm::radians(pitch), glm::vec3(1.0f, 0.0f, 0.0f));
    camera->transform.rotation = glm::normalize(yawRotation * camera->transform.rotation * pitchRotation);

    // Add some camera sway based on time
    float swayAmount = 0.005f;
    float swaySpeed = 2.0f;
    float verticalSway = std::sin(gameSystem.elapsedTime * swaySpeed) * swayAmount;
    float horizontalSway = std::cos(gameSystem.elapsedTime * swaySpeed * 0.7f) * swayAmount * 0.5f;
    glm::quat swayRotation = glm::angleAxis(glm::radians(verticalSway), glm::vec3(1.0f, 0.0f, 0.0f)) *
                             glm::angleAxis(glm::radians(horizontalSway), glm::vec3(0.0f, 0.0f, 1.0f));

    // Update the camera rotation
    camera->transform.rotation = camera->transform.rotation * swayRotation;

    return utils::Result<void>();
  };
  cameraObject.addComponent<game_objects::GenericComponent>(cameraBehaviour).unwrap();
  auto cameraIndex = scene.addGameObject(std::move(cameraObject)).unwrap();

  // Set up a player object
  auto playerBody = game_objects::GameObjectFactory::createEmptyGameObject("PlayerBody", glm::vec3(0.0f, 1.0f, 0.0f)).unwrap();
  auto playerBodyBehaviour = [=](game_system::GameSystem &gameSystem, game_objects::GameObject &gameObject) -> utils::Result<void> {
    auto camera = scenePtr->getActiveCamera().unwrap();

    float walkSpeed = 1.5f;
    float runSpeed = 3.0f;

    // Get the movement axes
    auto inputHandler = gameSystem.inputHandler->get();
    float sprintValue = inputHandler->getAxisValue("Run").unwrap();
    float moveSpeed = walkSpeed + (runSpeed - walkSpeed) * sprintValue;
    float vertical = glm::clamp(inputHandler->getAxisValue("Vertical").unwrap(), -1.0f, 1.0f);
    float horizontal = glm::clamp(inputHandler->getAxisValue("Horizontal").unwrap(), -1.0f, 1.0f);

    // Get the world movement axes
    glm::vec3 forward = camera->transform.forward();
    glm::vec3 right = camera->transform.right();

    // Get the player physics object
    game_objects::RigidBody *rigidBody = gameObject.getComponent<game_objects::RigidBody>();
    auto btRigidBody = (*gameSystem.physicsWorld)->getPhysicsObject(rigidBody->internalObject).unwrap()->rigidBody;

    // Prevent sleeping
    btRigidBody->activate(true);

    // Add the movement vector to the current velcity.
    btVector3 velocity = btRigidBody->getLinearVelocity();
    velocity.setX(forward.x * vertical * moveSpeed + right.x * horizontal * moveSpeed);
    velocity.setY(velocity.getY());
    velocity.setZ(forward.z * vertical * moveSpeed + right.z * horizontal * moveSpeed);
    btRigidBody->setLinearVelocity(velocity);

    // Update the camera position
    camera->transform.position = gameObject.transform.position + glm::vec3(0.0f, 0.5f, 0.0f);

    return utils::Result<void>();
  };
  playerBody.addComponent<game_objects::GenericComponent>(playerBodyBehaviour).unwrap();

  // Create a capsule collider for the player
  physics::PhysicsObject capsulePhysics = physics::PhysicsFactory::createCapsulePhysicsObject(0.5f, 1.0f, 1.0f, playerBody.transform).unwrap();
  capsulePhysics.setAngularFactor(0.0f, 0.0f, 0.0f);                                                            // Lock angular rotation
  auto capsulePhysicsHandle = (*gameSystem.physicsWorld)->addPhysicsObject(std::move(capsulePhysics)).unwrap(); // Register the physics object to the scene
  playerBody.addComponent<game_objects::RigidBody>(std::move(capsulePhysicsHandle)).unwrap();                   // Register the physics component to the player GameObject
  auto playerBodyIndex = scene.addGameObject(std::move(playerBody)).unwrap();                                   // Register the player GameObject to the scene

  // Set up a torch object
  auto torchObject = game_objects::GameObject("Torch"); // Initialise the torch GameObject
  torchObject.addComponent<game_objects::Light>(
                 game_objects::Light::Type::Spot,
                 glm::vec3(1.0f, 1.0f, 0.9f),
                 2.0f,  // Intensity
                 30.0f, // Range
                 17.5f, // Inner angle
                 45.5f  // Outer angle
                 )
      .unwrap(); // Add a light component
  auto torchBehaviour = [=](game_system::GameSystem &gameSystem, game_objects::GameObject &gameObject) -> utils::Result<void> {
    auto cameraResult = scenePtr->getActiveCamera();
    if (cameraResult.hasError()) {
      return utils::Result<void>(cameraResult.error());
    }
    auto camera = cameraResult.value();

    gameObject.transform.position = camera->transform.position;
    gameObject.transform.rotation = glm::slerp(gameObject.transform.rotation, camera->transform.rotation, 0.3f);

    return utils::Result<void>();
  }; // Add a torch behaviour script that damp-tracks the camera
  torchObject.addComponent<game_objects::GenericComponent>(torchBehaviour).unwrap(); // Register the torch behaviour
  auto torchIndex = scene.addGameObject(std::move(torchObject)).unwrap();            // Register the torch to the scene

  // Set up a key GameObject to unlock the final door. It is in the scene asset file
  bool *hasKey = new bool(false);                               // Reference value for if the player has collected the key
  auto *keyObject = scene.getGameObjectByName("key");           // Get the key object from the loaded scene asset
  auto *keyLight = scene.getGameObjectByName("key_light");      // Get the key light from the loaded scene asset
  auto *playerObject = scene.getGameObjectByName("PlayerBody"); // Get the reference to the player body
  auto keyBehaviour = [=](game_system::GameSystem &gameSystem, game_objects::GameObject &gameObject) -> utils::Result<void> {
    // If the player picked up the key, hide the key and its light
    if (*hasKey) {
      gameObject.setActive(false);
      keyLight->setActive(false);
    }

    // Calculate whether the key should be picked up by comparing the distance to the player
    float distanceThreshold = 2.0f;
    auto keyPosition = gameObject.transform.position;
    auto playerPosition = playerObject->transform.position;
    float distance = glm::distance(keyPosition, playerPosition);
    if (distance < distanceThreshold) { // Pick up the key if the player is close enough
      *hasKey = true;
    }

    return utils::Result<void>();
  };
  keyObject->addComponent<game_objects::GenericComponent>(keyBehaviour).unwrap(); // Register the key behaviour

  // Set up the door GameObject. It is already in the scene asset file
  auto *doorClosed = scene.getGameObjectByName("exit_door_closed"); // Get the door opened object from the scene asset
  auto *doorOpen = scene.getGameObjectByName("exit_door_open");     // Get the door closed object from the scene asset
  auto doorBehaviour = [=](game_system::GameSystem &gameSystem, game_objects::GameObject &gameObject) -> utils::Result<void> {
    if (!*hasKey) { // Don't do anything if the player doesn't have a key
      return utils::Result<void>();
    }

    // If the player has the key, open the final door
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
  doorClosed->addComponent<game_objects::GenericComponent>(doorBehaviour).unwrap(); // Register the door behaviour

  // Game loop
  while (!gameSystem.shouldClose()) {
    gameSystem.framePass(scene).unwrap();
    gameSystem.physicsPass(scene).unwrap();
    gameSystem.genericComponentPass(scene).unwrap();
  }

  return 0;
}
