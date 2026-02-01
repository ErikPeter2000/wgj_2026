#pragma once

#include "proc_world/core/material.h"
#include "proc_world/core/mesh.h"
#include "proc_world/core/utils/handle.h"

namespace proc_world::object_system {

/// @struct GameObject
/// @brief Represents a game object with associated mesh and material.
struct GameObject {
  utils::Handle<graphics::Mesh> mesh;         ///< Handle to the mesh associated with the game object.
  utils::Handle<graphics::Material> material; ///< Handle to the material associated with the game object.
};

} // namespace proc_world::object_system
