#pragma once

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
  /// @brief Default constructor.
  GameObject() : transform{}, name{}, components{} {}

  /// @brief Constructor with name initialization.
  /// @param name Name of the game object.
  explicit GameObject(const std::string &name) : transform{}, name{name}, components{} {}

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
  /// @return Reference to the newly added component.
  template <ComponentType T, typename... Args>
  T &addComponent(Args &&...args) {
    auto component = std::make_unique<T>(std::forward<Args>(args)...);
    T &ptr = *component;
    components.emplace_back(std::move(component));
    return ptr;
  }

private:
  std::vector<std::unique_ptr<Component>> components; ///< List of components attached to the game object.
};

} // namespace proc_world::game_objects
