#pragma once

#include "proc_world/core/game_objects/component.h"
#include "proc_world/core/game_objects/transform.h"
#include "proc_world/core/utils/result.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <memory>
#include <vector>

namespace proc_world::game_objects {

/// @concept ComponentType
/// @brief Concept to ensure a type is derived from Component.
template <typename T>
concept ComponentType = std::derived_from<T, Component>;

/// @struct GameObject
/// @brief Represents a game object with associated mesh and material.
class GameObject {
public:
  explicit GameObject(std::string_view name);

  Transform transform; ///< Transform of the game object.
  std::string name;    ///< Name of the game object.

  /// @brief Retrieves a component of the specified type T from the game object.
  /// @tparam T Type of the component to retrieve.
  /// @return Pointer to the component of type T, or nullptr if not found.
  template <ComponentType T>
  T *getComponent() const {
    for (auto &component : components) {
      if (auto casted = dynamic_cast<T *>(component.get())) {
        return casted;
      }
    }
    return nullptr;
  }

  /// @brief Adds a component of type T to the game object.
  /// @tparam T Type of the component to add.
  /// @tparam Args Types of the constructor arguments for the component.
  /// @param args Constructor arguments for the component.
  /// @return Pointer to the newly added component.
  template <ComponentType T, typename... Args>
  utils::Result<void> addComponent(Args &&...args) {
    if (componentsLocked) {
      return utils::Result<void>("GameObject components are locked and cannot be modified.");
    }
    if (getComponent<T>()) {
      return utils::Result<void>("Component of this type already exists in the GameObject.");
    }

    auto component = std::make_unique<T>(std::forward<Args>(args)...);
    components.emplace_back(std::move(component));
    return {};
  }

  /// @brief Locks the components of the game object, preventing further modifications.
  inline void lockComponents() {
    componentsLocked = true;
  }

  /// @brief Checks if the components of the game object are locked.
  /// @return True if components are locked, false otherwise.
  inline bool areComponentsLocked() const {
    return componentsLocked;
  }

private:
  std::vector<std::unique_ptr<Component>> components; ///< List of components attached to the game object.
  bool componentsLocked = false;                      ///< Flag to lock components from further modification.
};

} // namespace proc_world::game_objects
