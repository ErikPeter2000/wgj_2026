#pragma once

#include "proc_world/core/game_objects/game_object.h"

namespace proc_world::game_objects {

/// @struct Scene
/// @brief Represents a scene containing multiple game objects.
struct Scene {
  GameObject *camera = nullptr;        ///< Pointer to the active camera game object.
  std::vector<GameObject> gameObjects; ///< List of game objects in the scene.
};

} // namespace proc_world::game_objects
