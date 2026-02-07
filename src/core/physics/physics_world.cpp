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

PhysicsWorld::~PhysicsWorld() {
  if (!world)
    return;

  for (int i = world->getNumCollisionObjects() - 1; i >= 0; --i) {
    btCollisionObject *obj = world->getCollisionObjectArray()[i];
    btRigidBody *body = btRigidBody::upcast(obj);

    if (body && body->getMotionState())
      delete body->getMotionState();

    world->removeCollisionObject(obj);
    delete obj;
  }
}

utils::Result<utils::Handle<PhysicsObject>> PhysicsWorld::addPhysicsObject(PhysicsObject &&physicsObject) {
  if (!world) {
    return utils::Result<utils::Handle<PhysicsObject>>(std::string("Physics world not initialized"));
  }

  auto handle = physicsObjects.add(std::move(physicsObject));
  return utils::Result<utils::Handle<PhysicsObject>>(handle);
}

utils::Result<PhysicsObject *> PhysicsWorld::getPhysicsObject(const utils::Handle<PhysicsObject> &handle) {
  return physicsObjects.get(handle);
}

utils::Result<void> PhysicsWorld::update(float dt) {
  if (!world) {
    return utils::Result<void>(std::string("Physics world not initialized"));
  }
  world->stepSimulation(dt);
  return utils::Result<void>();
}
