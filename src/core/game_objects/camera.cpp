#include "proc_world/core/game_objects/camera.h"

#include "proc_world/core/game_objects/game_object.h"

using namespace proc_world;
using namespace proc_world::game_objects;

utils::Result<glm::mat4> Camera::getViewMatrix() const {
  if (!owner) {
    return utils::Result<glm::mat4>("Camera component does not have an owning GameObject.");
  }
  glm::mat4 translation = glm::translate(glm::mat4(1.0f), -owner->transform.position);
  glm::mat4 rotation = glm::mat4(glm::conjugate(owner->transform.rotation));
  glm::mat4 scale = glm::scale(glm::mat4(1.0f), 1.0f / owner->transform.scale);
  return rotation * scale * translation;
}
