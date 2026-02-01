#pragma once

#include "proc_world/core/graphics/material.h"
#include "proc_world/core/graphics/mesh.h"
#include "proc_world/core/utils/handle.h"

namespace proc_world::game_objects {

/// @struct GameObject
/// @brief Represents a game object with associated mesh and material.
struct GameObject {
  utils::Handle<graphics::Mesh> mesh;         ///< Handle to the mesh associated with the game object.
  utils::Handle<graphics::Material> material; ///< Handle to the material associated with the game object.
};

} // namespace proc_world::game_objects
