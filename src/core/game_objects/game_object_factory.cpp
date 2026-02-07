#include "proc_world/core/game_objects/game_object_factory.h"

#include <glm/gtc/quaternion.hpp>

#include "proc_world/core/game_objects/camera.h"
#include "proc_world/core/game_objects/component.h"
#include "proc_world/core/game_objects/game_object.h"
#include "proc_world/core/game_objects/light.h"
#include "proc_world/core/game_objects/mesh_renderer.h"

using namespace proc_world;
using namespace proc_world::game_objects;

utils::Result<GameObject> GameObjectFactory::createEmptyGameObject(std::string_view name, glm::vec3 position) {
  GameObject gameObject(name);
  gameObject.transform.position = position;
  return gameObject;
}

utils::Result<GameObject> GameObjectFactory::createMeshGameObject(
    std::string_view name,
    glm::vec3 position,
    utils::Handle<graphics::Mesh> meshHandle,
    utils::Handle<graphics::Material> materialHandle) {
  GameObject gameObject(name);
  gameObject.transform.position = position;
  PROPAGATE_ERROR(gameObject.addComponent<MeshRenderer>(meshHandle, materialHandle));

  return gameObject;
}

utils::Result<GameObject> GameObjectFactory::createCameraGameObject(
    std::string_view name,
    glm::vec3 position,
    glm::vec3 forward,
    float fov,
    float aspectRatio,
    float nearPlane,
    float farPlane) {
  GameObject gameObject(name);
  gameObject.transform.position = position;
  // Calculate rotation from forward vector
  glm::vec3 normalizedForward = glm::normalize(forward);
  glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
  glm::vec3 right = glm::normalize(glm::cross(normalizedForward, up));
  glm::vec3 cameraUp = glm::cross(right, normalizedForward);

  glm::mat3 rotationMatrix(right, cameraUp, -normalizedForward);

  gameObject.transform.rotation = glm::quat_cast(rotationMatrix);
  PROPAGATE_ERROR(gameObject.addComponent<Camera>(fov, aspectRatio, nearPlane, farPlane));

  return gameObject;
}

utils::Result<GameObject> GameObjectFactory::createLightGameObject(
    std::string_view name,
    glm::vec3 position,
    glm::vec3 color,
    float intensity) {
  GameObject gameObject(name);
  gameObject.transform.position = position;
  PROPAGATE_ERROR(gameObject.addComponent<Light>(Light::Type::Point, color, intensity));

  return gameObject;
}
