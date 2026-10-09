#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

namespace wgj_2026::game_objects {

class GameObject; // Forward declaration of GameObject to avoid circular dependency.

/// @class Component
/// @brief Base class for all components that can be attached to a GameObject.
///
/// Components define specific behaviors or properties of GameObjects.
///
class Component {
public:
  /// @brief Virtual destructor.
  virtual ~Component() = default;

  inline void setOwner(GameObject *newOwner) { owner = newOwner; }

protected:
  /// @brief Constructor.
  explicit Component(GameObject *owner) : owner(owner) {}

  GameObject *owner = nullptr; ///< Pointer to the owning GameObject.
};

} // namespace wgj_2026::game_objects
