#pragma once

#include <btBulletDynamicsCommon.h>
#include <memory>

#include "proc_world/core/physics/physics_object.h"
#include "proc_world/core/utils/handle.h"
#include "proc_world/core/utils/resource_store.h"
#include "proc_world/core/utils/result.h"

namespace proc_world::physics {

typedef btCollisionShape CollisionShape;

class PhysicsWorld {
public:
  bool enabled = true;

  PhysicsWorld();
  ~PhysicsWorld() = default;

  utils::Result<utils::Handle<PhysicsObject>> addPhysicsObject(PhysicsObject &&physicsObject);

  utils::Result<void> setPhysicsObjectActive(const utils::Handle<PhysicsObject> &handle, bool active);

  utils::Result<PhysicsObject *> getPhysicsObject(const utils::Handle<PhysicsObject> &handle);

  utils::Result<void> update(float dt);

private:
  std::unique_ptr<btBroadphaseInterface> broadphase;
  std::unique_ptr<btDefaultCollisionConfiguration> config;
  std::unique_ptr<btCollisionDispatcher> dispatcher;
  std::unique_ptr<btSequentialImpulseConstraintSolver> solver;
  std::unique_ptr<btDiscreteDynamicsWorld> world;

  utils::ResourceStore<PhysicsObject> physicsObjects;
};

} // namespace proc_world::physics
