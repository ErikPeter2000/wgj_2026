#pragma once

#include <string_view>

#include "wgj_2026/core/game_objects/transform.h"
#include "wgj_2026/core/graphics/mesh.h"
#include "wgj_2026/core/physics/physics_object.h"
#include "wgj_2026/core/utils/result.h"

namespace wgj_2026::physics {

class PhysicsFactory {
public:
  static utils::Result<PhysicsObject> createBoxPhysicsObject(float width, float height, float depth, float mass, const game_objects::Transform &transform, bool staticObject = false);

  static utils::Result<PhysicsObject> createSpherePhysicsObject(float radius, float mass, const game_objects::Transform &transform, bool staticObject = false);

  static utils::Result<PhysicsObject> createCapsulePhysicsObject(float radius, float height, float mass, const game_objects::Transform &transform, bool staticObject = false);

  static utils::Result<PhysicsObject> createStaticMeshPhysicsObject(std::vector<graphics::Mesh *> meshes, std::string_view positionAttributeName, const game_objects::Transform &transform);
};

} // namespace wgj_2026::physics
