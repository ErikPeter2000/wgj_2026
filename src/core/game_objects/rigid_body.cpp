#include "wgj_2026/core/game_objects/rigid_body.h"

#include "wgj_2026/core/game_objects/game_object.h"

using namespace wgj_2026;
using namespace wgj_2026::game_objects;

utils::Result<void> RigidBody::updateFromPhysics(physics::PhysicsWorld &physicsWorld) {
  // Try to get the physics object
  auto physicsObjectResult = physicsWorld.getPhysicsObject(internalObject);

  // Check for errors, unpack the object otherwise
  if (physicsObjectResult.hasError()) {
    return utils::Result<void>(physicsObjectResult.error());
  }
  physics::PhysicsObject *physicsObject = physicsObjectResult.value();

  if (!owner) {
    return utils::Result<void>("RigidBody component does not have an owning GameObject.");
  }

  // Update the GameObject's transform based on the physics transform
  btTransform transform;
  physicsObject->rigidBody->getMotionState()->getWorldTransform(transform);

  // Set GameObject position and rotation
  owner->transform.position = glm::vec3(transform.getOrigin().getX(), transform.getOrigin().getY(), transform.getOrigin().getZ());
  owner->transform.rotation = glm::quat(transform.getRotation().getW(), transform.getRotation().getX(), transform.getRotation().getY(), transform.getRotation().getZ());

  return utils::Result<void>();
}
