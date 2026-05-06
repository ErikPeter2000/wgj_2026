#include "proc_world/core/physics/physics_world.h"

using namespace proc_world;
using namespace proc_world::physics;

PhysicsWorld::PhysicsWorld() {
  // Set up Bullet physics world
  broadphase = std::make_unique<btDbvtBroadphase>();
  config = std::make_unique<btDefaultCollisionConfiguration>();
  dispatcher = std::make_unique<btCollisionDispatcher>(config.get());
  solver = std::make_unique<btSequentialImpulseConstraintSolver>();
  world = std::make_unique<btDiscreteDynamicsWorld>(
      dispatcher.get(),
      broadphase.get(),
      solver.get(),
      config.get());
  world->setGravity(btVector3(0, -9.81f, 0));
}

utils::Result<utils::Handle<PhysicsObject>> PhysicsWorld::addPhysicsObject(PhysicsObject &&physicsObject) {
  if (!world) {
    return utils::Result<utils::Handle<PhysicsObject>>(std::string("Physics world not initialized"));
  }

  // Add rigid body to the Bullet world before storing
  if (physicsObject.rigidBody) {
    world->addRigidBody(physicsObject.rigidBody);
  }

  auto handle = physicsObjects.add(std::move(physicsObject));
  return utils::Result<utils::Handle<PhysicsObject>>(handle);
}

utils::Result<void> PhysicsWorld::setPhysicsObjectActive(const utils::Handle<PhysicsObject> &handle, bool active) {
  auto physicsObjectResult = physicsObjects.get(handle);
  if (physicsObjectResult.hasError()) {
    return utils::Result<utils::Handle<PhysicsObject>>(physicsObjectResult.error());
  }
  PhysicsObject *obj = physicsObjectResult.value();
  obj->active = active;
  return utils::Result<void>();
}

utils::Result<PhysicsObject *> PhysicsWorld::getPhysicsObject(const utils::Handle<PhysicsObject> &handle) {
  return physicsObjects.get(handle);
}

utils::Result<void> PhysicsWorld::update(float dt) {
  if (!world) {
    return utils::Result<void>(std::string("Physics world not initialized"));
  }
  if (enabled) {
    // Update activation state for all physics objects
    for (const auto &slot : physicsObjects) {
      auto &object = slot.resource;
      if (object.rigidBody) {
        if (object.active) {
          object.rigidBody->activate();
        } else {
          object.rigidBody->setActivationState(DISABLE_SIMULATION);
        }
      }
    }

    // Use fixed timestep with sub-stepping for stable simulation
    // maxSubSteps=10, fixedTimeStep=1/60 ensures stability even with variable framerates
    world->stepSimulation(dt, 10, 1.0f / 60.0f);
  }
  return utils::Result<void>();
}
