#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

namespace proc_world::game_objects {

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

// class GenericComponent : public Component {
// public:
//   using ComponentCallback = std::function<void(graphics::RenderSystem &)>;
//
//   ComponentCallback callback; ///< Callback function for custom rendering logic.
//
//   /// @brief Constructs a GenericComponent with the given render callback.
//   /// @param renderCallback Callback function for custom rendering logic.
//   GenericComponent(GameObject *owner, ComponentCallback renderCallback)
//       : Component(owner), callback(std::move(renderCallback)) {}
//
//   /// @brief Executes the callback for this component.
//   /// @param renderSystem The render system to pass to the callback.
//   void execute(graphics::RenderSystem &renderSystem) {
//     if (callback) {
//       callback(renderSystem);
//     }
//   }
// };

} // namespace proc_world::game_objects
