#pragma once

#include "proc_world/core/utils/result.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <memory>
#include <vector>

namespace proc_world::game_objects {

class Component; // Forward declaration

/// @concept ComponentType
/// @brief Concept to ensure a type is derived from Component.
template <typename T>
concept ComponentType = std::derived_from<T, Component>;

/// @class Transform
/// @brief Represents the position, rotation, and scale of a game object.
class Transform {
public:
  glm::vec3 position{0.0f, 0.0f, 0.0f};       ///< Position of the object in 3D space.
  glm::quat rotation{1.0f, 0.0f, 0.0f, 0.0f}; ///< Rotation of the object as a quaternion (w, x, y, z).
  glm::vec3 scale{1.0f, 1.0f, 1.0f};          ///< Scale of the object along each axis.

  /// @brief Computes the model matrix based on position, rotation, and scale.
  /// @return The model matrix as a glm::mat4.
  glm::mat4 getModelMatrix() const {
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, position);
    model = model * glm::mat4_cast(rotation);
    model = glm::scale(model, scale);
    return model;
  }
};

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
