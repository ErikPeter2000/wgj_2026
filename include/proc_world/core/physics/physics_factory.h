#pragma once

#include <string_view>

#include "proc_world/core/game_objects/transform.h"
#include "proc_world/core/graphics/mesh.h"
#include "proc_world/core/physics/physics_object.h"
#include "proc_world/core/utils/result.h"

namespace proc_world::physics {

class PhysicsFactory {
public:
  static utils::Result<PhysicsObject> createBoxPhysicsObject(float width, float height, float depth, float mass, const game_objects::Transform &transform, bool staticObject = false);

  static utils::Result<PhysicsObject> createSpherePhysicsObject(float radius, float mass, const game_objects::Transform &transform, bool staticObject = false);

  static utils::Result<PhysicsObject> createCapsulePhysicsObject(float radius, float height, float mass, const game_objects::Transform &transform, bool staticObject = false);

  static utils::Result<PhysicsObject> createStaticMeshPhysicsObject(std::vector<graphics::Mesh *> meshes, std::string_view positionAttributeName, const game_objects::Transform &transform);
};

} // namespace proc_world::physics
