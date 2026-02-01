#pragma once

#include "proc_world/core/game_object.h"

namespace proc_world::object_system {

struct Scene {
  std::vector<GameObject> gameObjects; ///< List of game objects in the scene.
};

} // namespace proc_world::object_system
