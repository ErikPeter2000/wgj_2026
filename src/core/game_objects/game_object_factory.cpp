#include "proc_world/core/game_objects/game_object_factory.h"

#include <glm/gtc/quaternion.hpp>

#include "proc_world/core/game_objects/component.h" // Needed to resolve forward declaration

using namespace proc_world;
using namespace proc_world::game_objects;

utils::Result<GameObject> GameObjectFactory::createEmptyGameObject(glm::vec3 position) {
  GameObject gameObject;
  gameObject.transform.position = position;
  return gameObject;
}

utils::Result<GameObject> GameObjectFactory::createMeshGameObject(
    glm::vec3 position,
    utils::Handle<graphics::Mesh> meshHandle,
    utils::Handle<graphics::Material> materialHandle) {
  GameObject gameObject;
  gameObject.transform.position = position;
  gameObject.addComponent<MeshRenderer>(meshHandle, materialHandle);
  return gameObject;
}

utils::Result<GameObject> GameObjectFactory::createCameraGameObject(
    glm::vec3 position,
    glm::vec3 forward,
    float fov,
    float aspectRatio,
    float nearPlane,
    float farPlane) {
  GameObject gameObject;
  gameObject.transform.position = position;
  // Calculate rotation from forward vector
  glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
  glm::vec3 right = glm::normalize(glm::cross(up, forward));
  up = glm::normalize(glm::cross(forward, right));

  glm::mat4 rotationMatrix = glm::mat4(1.0f);
  rotationMatrix[0] = glm::vec4(right, 0.0f);
  rotationMatrix[1] = glm::vec4(up, 0.0f);
  rotationMatrix[2] = glm::vec4(-forward, 0.0f);

  gameObject.transform.rotation = glm::quat_cast(rotationMatrix);
  gameObject.addComponent<Camera>(fov, aspectRatio, nearPlane, farPlane);

  return gameObject;
}
