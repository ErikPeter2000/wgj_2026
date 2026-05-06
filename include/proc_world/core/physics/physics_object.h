#pragma once

#include <btBulletDynamicsCommon.h>

namespace proc_world::physics {

class PhysicsObject {
public:
  btCollisionShape *collisionShape;
  btRigidBody *rigidBody;
  btMotionState *motionState;
  bool active = true;

  PhysicsObject(btCollisionShape *shape, btRigidBody *body)
      : collisionShape(shape), rigidBody(body), motionState(nullptr) {}

  PhysicsObject(btCollisionShape *shape, btRigidBody *body, btMotionState *motion)
      : collisionShape(shape), rigidBody(body), motionState(motion) {}

  ~PhysicsObject();

  PhysicsObject(PhysicsObject &&other) noexcept;
  PhysicsObject &operator=(PhysicsObject &&other) noexcept;

  PhysicsObject(const PhysicsObject &) = delete;
  PhysicsObject &operator=(const PhysicsObject &) = delete;

  inline void setAngularFactor(float x, float y, float z) {
    rigidBody->setAngularFactor(btVector3(x, y, z));
  }
};

} // namespace proc_world::physics
