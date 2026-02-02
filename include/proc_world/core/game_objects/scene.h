#pragma once

#include <cstddef>
#include <vector>

#include "proc_world/core/game_objects/game_object.h"
#include "proc_world/core/game_objects/component.h"
#include "proc_world/core/utils/result.h"


namespace proc_world::game_objects {

/// @struct Scene
/// @brief Represents a scene containing multiple game objects.
class Scene {
 public:
  std::vector<GameObject> gameObjects; ///< List of game objects in the scene.

  /// @brief Retrieves a pointer to the camera game object.
  /// @return Pointer to the camera game object, or nullptr if index is out of bounds.
  utils::Result<GameObject*> getCamera() {
    if (cameraIndex >= gameObjects.size()) {
      return utils::Result<GameObject*>("Camera index is out of bounds");
    }
    return &gameObjects[cameraIndex];
  }

  /// @brief Retrieves the active camera index.
  /// @return Index of the active camera game object.
  inline size_t getCameraIndex() const noexcept {
    return cameraIndex;
  }

  /// @brief Sets the active camera index.
  /// @param index Index of the camera game object to set as active.
  /// @return Result indicating success or failure of the operation.
  inline utils::Result<void> setCameraIndex(size_t index) {
    if (index >= gameObjects.size()) {
      return utils::Result<void>("Camera index is out of bounds");
    }
    if (!gameObjects[index].getComponent<Camera>()) {
      return utils::Result<void>("Game object at the specified index does not have a Camera component");
    }
    cameraIndex = index;
    return utils::Result<void>();
  }
private:
  size_t cameraIndex = 0;         ///< Index of the active camera game object in gameObjects.
};

} // namespace proc_world::game_objects
