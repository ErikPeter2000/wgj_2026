#include "proc_world/core/game_objects/component.h"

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

utils::Result<void> RigidBody::updateFromPhysics(physics::PhysicsWorld &physicsWorld) {
  auto physicsObjectResult = physicsWorld.getPhysicsObject(internalObject);
  if (physicsObjectResult.hasError()) {
    return utils::Result<void>(physicsObjectResult.error());
  }
  physics::PhysicsObject *physicsObject = physicsObjectResult.value();

  if (!owner) {
    return utils::Result<void>("RigidBody component does not have an owning GameObject.");
  }

  btTransform transform;
  physicsObject->rigidBody->getMotionState()->getWorldTransform(transform);

  owner->transform.position = glm::vec3(transform.getOrigin().getX(), transform.getOrigin().getY(), transform.getOrigin().getZ());
  owner->transform.rotation = glm::quat(transform.getRotation().getW(), transform.getRotation().getX(), transform.getRotation().getY(), transform.getRotation().getZ());

  return utils::Result<void>();
}
