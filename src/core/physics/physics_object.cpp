#include "proc_world/core/physics/physics_object.h"

using namespace proc_world;
using namespace proc_world::physics;

PhysicsObject::~PhysicsObject() {
  if (rigidBody) {
    delete rigidBody;
    rigidBody = nullptr;
  }
  if (collisionShape) {
    delete collisionShape;
    collisionShape = nullptr;
  }
  if (motionState) {
    delete motionState;
    motionState = nullptr;
  }
}

PhysicsObject::PhysicsObject(PhysicsObject &&other) noexcept
    : collisionShape(other.collisionShape), rigidBody(other.rigidBody), motionState(other.motionState) {
  other.collisionShape = nullptr;
  other.rigidBody = nullptr;
  other.motionState = nullptr;
}

PhysicsObject &PhysicsObject::operator=(PhysicsObject &&other) noexcept {
  if (this != &other) {
    // Clean up existing resources
    if (rigidBody) {
      delete rigidBody;
    }
    if (collisionShape) {
      delete collisionShape;
    }
    if (motionState) {
      delete motionState;
    }

    // Move resources from other
    collisionShape = other.collisionShape;
    rigidBody = other.rigidBody;
    motionState = other.motionState;

    // Nullify other's pointers
    other.collisionShape = nullptr;
    other.rigidBody = nullptr;
    other.motionState = nullptr;
  }
  return *this;
}
