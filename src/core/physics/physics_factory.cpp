#include "proc_world/core/physics/physics_factory.h"

#include <btBulletDynamicsCommon.h>
#include <glm/gtc/quaternion.hpp>
#include <memory>
#include <string_view>
#include <vector>

using namespace proc_world;
using namespace proc_world::physics;

utils::Result<PhysicsObject> PhysicsFactory::createBoxPhysicsObject(float width, float height, float depth, float mass, const game_objects::Transform &transform, bool staticObject) {
  auto shape = new btBoxShape(btVector3(width / 2.0f, height / 2.0f, depth / 2.0f));
  btVector3 inertia(0, 0, 0);
  if (mass > 0.0f) {
    shape->calculateLocalInertia(mass, inertia);
  }

  // Initialize motion state with the transform's position and rotation
  btTransform startTransform;
  startTransform.setOrigin(btVector3(transform.position.x, transform.position.y, transform.position.z));
  startTransform.setRotation(btQuaternion(transform.rotation.x, transform.rotation.y, transform.rotation.z, transform.rotation.w));
  auto *motionState = new btDefaultMotionState(startTransform);
  auto *body = new btRigidBody(mass, motionState, shape, inertia);
  body->setLinearVelocity(btVector3(0, 0, 0));
  body->setAngularVelocity(btVector3(0, 0, 0));
  if (staticObject) {
    body->setCollisionFlags(body->getCollisionFlags() | btCollisionObject::CF_STATIC_OBJECT);
    body->setActivationState(ACTIVE_TAG);
  }
  return PhysicsObject(shape, body, motionState);
}

utils::Result<PhysicsObject> PhysicsFactory::createSpherePhysicsObject(float radius, float mass, const game_objects::Transform &transform, bool staticObject) {
  auto shape = new btSphereShape(radius);
  btVector3 inertia(0, 0, 0);
  if (mass > 0.0f) {
    shape->calculateLocalInertia(mass, inertia);
  }

  btTransform startTransform;
  startTransform.setOrigin(btVector3(transform.position.x, transform.position.y, transform.position.z));
  startTransform.setRotation(btQuaternion(transform.rotation.x, transform.rotation.y, transform.rotation.z, transform.rotation.w));
  auto *motionState = new btDefaultMotionState(startTransform);
  auto *body = new btRigidBody(mass, motionState, shape, inertia);
  body->setLinearVelocity(btVector3(0, 0, 0));
  body->setAngularVelocity(btVector3(0, 0, 0));
  if (staticObject) {
    body->setCollisionFlags(body->getCollisionFlags() | btCollisionObject::CF_STATIC_OBJECT);
    body->setActivationState(ACTIVE_TAG);
  }
  return PhysicsObject(shape, body, motionState);
}

utils::Result<PhysicsObject> PhysicsFactory::createCapsulePhysicsObject(float radius, float height, float mass, const game_objects::Transform &transform, bool staticObject) {
  auto shape = new btCapsuleShape(radius, height);
  btVector3 inertia(0, 0, 0);
  if (mass > 0.0f) {
    shape->calculateLocalInertia(mass, inertia);
  }

  btTransform startTransform;
  startTransform.setOrigin(btVector3(transform.position.x, transform.position.y, transform.position.z));
  startTransform.setRotation(btQuaternion(transform.rotation.x, transform.rotation.y, transform.rotation.z, transform.rotation.w));
  auto *motionState = new btDefaultMotionState(startTransform);
  auto *body = new btRigidBody(mass, motionState, shape, inertia);
  body->setLinearVelocity(btVector3(0, 0, 0));
  body->setAngularVelocity(btVector3(0, 0, 0));
  if (staticObject) {
    body->setCollisionFlags(body->getCollisionFlags() | btCollisionObject::CF_STATIC_OBJECT);
    body->setActivationState(ACTIVE_TAG);
  }
  return PhysicsObject(shape, body, motionState);
}

utils::Result<PhysicsObject> PhysicsFactory::createStaticMeshPhysicsObject(std::vector<graphics::Mesh *> meshes, std::string_view positionAttributeName, const game_objects::Transform &transform) {
  auto triangleMesh = std::make_unique<btTriangleMesh>();

  for (graphics::Mesh *mesh : meshes) {

    // Get position attribute
    auto positionAttrResult = mesh->getVertexAttribute(positionAttributeName);
    if (positionAttrResult.hasError()) {
      return utils::Result<PhysicsObject>(positionAttrResult.error());
    }
    graphics::VertexAttribute positionAttr = positionAttrResult.value();

    // Helper lambda to convert vertex data to btVector3
    auto vertexToBtVector3 = [&](size_t vertexIndex) -> btVector3 {
      size_t floatIndex = vertexIndex * mesh->floatsPerVertex + positionAttr.offset;
      return btVector3(mesh->vertexData[floatIndex], mesh->vertexData[floatIndex + 1], mesh->vertexData[floatIndex + 2]);
    };

    // Create triangle mesh
    if (mesh->indexed) {
      for (size_t i = 0; i < mesh->indices.size(); i += 3) {
        btVector3 v0 = vertexToBtVector3(mesh->indices[i]);
        btVector3 v1 = vertexToBtVector3(mesh->indices[i + 1]);
        btVector3 v2 = vertexToBtVector3(mesh->indices[i + 2]);
        triangleMesh->addTriangle(v0, v1, v2);
      }
    } else {
      for (size_t i = 0; i < mesh->vertexCount; i += 3) {
        btVector3 v0 = vertexToBtVector3(i);
        btVector3 v1 = vertexToBtVector3(i + 1);
        btVector3 v2 = vertexToBtVector3(i + 2);
        triangleMesh->addTriangle(v0, v1, v2);
      }
    }
  }

  auto shape = new btBvhTriangleMeshShape(triangleMesh.release(), true);
  btTransform startTransform;
  startTransform.setOrigin(btVector3(transform.position.x, transform.position.y, transform.position.z));
  startTransform.setRotation(btQuaternion(transform.rotation.x, transform.rotation.y, transform.rotation.z, transform.rotation.w));
  auto *motionState = new btDefaultMotionState(startTransform);
  auto *body = new btRigidBody(0.0f, motionState, shape);
  return PhysicsObject(shape, body);
}
