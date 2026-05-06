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
/// @brief Represents a named entity in the scene.
///
/// Each GameObject has a Transform for position, rotation, and scale.
/// A GameObject can have multiple components attached, defining its behavior and properties. It
/// can only have one component of each type.
/// The GameObject's components store can be locked to prevent further additions. The components
/// themselves can still be modified after locking.
///
class GameObject {
public:
  /// @brief Default constructor.
  GameObject() = default;

  /// @brief Constructor with specified name.
  /// @param name Name of the game object.
  explicit GameObject(std::string_view name);

  Transform transform; ///< Transform of the game object.
  std::string name;    ///< Name of the game object.

  /// @brief Retrieves a component of a specified type from the game object.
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
  /// Only one component of each type can be added to a GameObject.
  /// Components cannot be added if the game object's components are locked.
  /// @tparam T Type of the component to add.
  /// @tparam Args Types of the constructor arguments for the component.
  /// @param args Constructor arguments for the component.
  /// @return Result indicating success or failure of the addition.
  template <ComponentType T, typename... Args>
  utils::Result<void> addComponent(Args &&...args) {
    if (componentsLocked) {
      return utils::Result<void>("GameObject components are locked and cannot be modified.");
    }
    if (getComponent<T>()) {
      return utils::Result<void>("Component of this type already exists in the GameObject.");
    }

    auto component = std::make_unique<T>(this, std::forward<Args>(args)...);
    components.emplace_back(std::move(component));
    return {};
  }

  /// @brief Locks the components of the game object, preventing further additions.
  inline void lockComponents() {
    componentsLocked = true;
    syncComponents();
  }

  /// @brief Locks the components of the game object, preventing further additions.
  inline void syncComponents() {
    for (auto &component : components) {
      component->setOwner(this);
    }
  }

  /// @brief Checks if the components of the game object are locked.
  /// @return True if components are locked, false otherwise.
  inline bool areComponentsLocked() const {
    return componentsLocked;
  }

  /// @brief Checks if the game object is active.
  /// @return True if active, false otherwise.
  inline bool isActive() const {
    return active;
  }

  /// @brief Sets the active state of the game object.
  /// When inactive, rendering and component behavior will not be evaluated.
  /// @param value True to activate, false to deactivate.
  inline void setActive(bool value) {
    active = value;
  }

private:
  std::vector<std::unique_ptr<Component>> components; ///< List of components attached to the game object.
  bool componentsLocked = false;                      ///< Flag to lock components from further modification.
  bool active = true;                                 ///< Flag to determine if the game object is active.
};

} // namespace proc_world::game_objects
