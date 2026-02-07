#pragma once

#include <functional>

#include "proc_world/core/game_objects/component.h"
#include "proc_world/core/game_syste/game_system.h"

namespace proc_world::game_objects {

class GenericComponent : public Component {
public:
  using ComponentCallback = std::function<void(graphics::RenderSystem &)>;

  ComponentCallback callback; ///< Callback function for custom rendering logic.

  /// @brief Constructs a GenericComponent with the given render callback.
  /// @param renderCallback Callback function for custom rendering logic.
  GenericComponent(GameObject *owner, ComponentCallback renderCallback)
      : Component(owner), callback(std::move(renderCallback)) {}

  /// @brief Executes the callback for this component.
  /// @param renderSystem The render system to pass to the callback.
  void execute(graphics::RenderSystem &renderSystem) {
    if (callback) {
      callback(renderSystem);
    }
  }
};

} // namespace proc_world::game_objects
