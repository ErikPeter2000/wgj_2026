#pragma once

#include "proc_world/core/game_objects/component.h"
#include "proc_world/core/physics/physics_object.h"
#include "proc_world/core/physics/physics_world.h"
#include "proc_world/core/utils/handle.h"
#include "proc_world/core/utils/result.h"

namespace proc_world::game_objects {

// @class RigidBody
// @brief Component representing a rigid body for physics simulation.
class RigidBody : public Component {
public:
  utils::Handle<physics::PhysicsObject> internalObject; ///< Handle to the physics object representing the rigid body.

  /// @brief Constructs a RigidBody with the given Bullet rigid body handle.
  /// @param bodyHandle Handle to the Bullet rigid body.
  RigidBody(GameObject *owner, const utils::Handle<physics::PhysicsObject> &physicsObjectHandle)
      : Component(owner), internalObject(physicsObjectHandle) {}

  /// @brief Updates the GameObject's transform based on the physics simulation.
  /// @param physicsWorld The physics world containing the rigid body.
  /// @return Result indicating success or failure of the update operation.
  utils::Result<void> updateFromPhysics(physics::PhysicsWorld &physicsWorld);
};

} // namespace proc_world::game_objects
