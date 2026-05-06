#pragma once

#include <cstddef>
#include <memory>
#include <optional>
#include <stdint.h>
#include <vector>

#include "proc_world/core/game_objects/game_object.h"
#include "proc_world/core/utils/result.h"

namespace proc_world::game_objects {

/// @class Scene
/// @brief Container for managing game objects.
class Scene {
public:
  /// @brief Gets a reference to a game object by its handle.
  /// @param index The handle of the game object to retrieve.
  /// @return Result containing a pointer to the game object or an error message.
  utils::Result<GameObject *> getGameObject(size_t index);

  /// @brief Gets a const reference to a game object by its handle.
  /// @param index The handle of the game object to retrieve.
  /// @return Result containing a const pointer to the game object or an error message.
  utils::Result<const GameObject *> getGameObjectConst(size_t index) const;

  /// @brief Gets a game object by name.
  /// @param name The name of the game object to retrieve.
  /// @return Pointer to the game object if found, nullptr otherwise.
  GameObject *getGameObjectByName(std::string_view name);

  /// @brief Gets a const game object by name.
  /// @param name The name of the game object to retrieve.
  /// @return Const pointer to the game object if found, nullptr otherwise.
  const GameObject *getGameObjectByNameConst(std::string_view name) const;

  /// @brief Adds a game object to the scene.
  /// @param gameObject The game object to add.
  /// @return Result containing the handle of the added game object or an error message.
  utils::Result<size_t> addGameObject(GameObject &&gameObject);

  /// @brief Gets a reference to the active camera game object.
  /// @return Result containing a pointer to the active camera game object or an error message if
  ///         the camera is not set.
  utils::Result<GameObject *> getActiveCamera();

  /// @brief Sets the active camera by its handle.
  /// @param cameraIndex The handle of the camera to set as active.
  /// @return Result indicating success or failure of the operation.
  utils::Result<void> setActiveCamera(size_t cameraIndex);

  /// @brief Returns a constant iterator to the beginning of the game objects.
  /// @return Iterator to the beginning of the game objects.
  inline std::vector<std::unique_ptr<GameObject>>::const_iterator begin() const { return gameObjects.cbegin(); }

  /// @brief Returns a constant iterator to the end of the game objects.
  /// @return Iterator to the end of the game objects.
  inline std::vector<std::unique_ptr<GameObject>>::const_iterator end() const { return gameObjects.cend(); }

  /// @brief Gets the list of light indices in the scene.
  /// @return Constant reference to the vector of light game object indices.
  inline const std::vector<size_t> &getLights() const { return lights; }

  /// @brief Gets the list of camera indices in the scene.
  /// @return Constant reference to the vector of camera game object indices.
  inline const std::vector<size_t> &getCameras() const { return cameras; }

  /// @brief Gets a list of game objects that have a component of type T.
  /// @tparam T The type of component to filter by.
  /// @return A vector of pointers to game objects that have the component.
  template <ComponentType T>
  std::vector<GameObject *> getGameObjectsWithComponent() {
    std::vector<GameObject *> result;
    for (auto &gameObject : gameObjects) {
      if (gameObject->getComponent<T>()) {
        result.push_back(gameObject.get());
      }
    }
    return result;
  }

private:
  std::vector<std::unique_ptr<GameObject>> gameObjects; ///< List of game objects in the scene.
  std::optional<size_t> activeCameraIndex;              ///< Handle of the active camera game object.
  std::vector<size_t> cameras;                          ///< List of camera game object handles.
  std::vector<size_t> lights;                           ///< List of light game object handles.

  /// @brief Processes a new game object before adding it to the scene.
  /// Adds the game object to relevant lists (e.g., cameras, lights) based on its components.
  /// The gameObject's components are locked to prevent further modification.
  /// @param gameObject The game object to process.
  /// @return Result containing the handle of the processed game object or an error message.
  utils::Result<size_t> processNewGameObject(GameObject &&gameObject);
};

} // namespace proc_world::game_objects
