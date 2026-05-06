#pragma once

#include <functional>

#include "proc_world/core/game_objects/component.h"
#include "proc_world/core/game_system/game_system.h"
#include "proc_world/core/utils/result.h"

namespace proc_world::game_objects {

using GenericComponentCallback = std::function<utils::Result<void>(game_system::GameSystem &, GameObject &gameObject)>;

class GenericComponent : public Component {
public:
  GenericComponentCallback callback; ///< Callback function for custom rendering logic.

  /// @brief Constructs a GenericComponent with the given render callback.
  /// @param renderCallback Callback function for custom rendering logic.
  GenericComponent(GameObject *owner, GenericComponentCallback renderCallback)
      : Component(owner), callback(std::move(renderCallback)) {}

  /// @brief Executes the callback for this component.
  /// @param renderSystem The render system to pass to the callback.
  inline utils::Result<void> execute(game_system::GameSystem &gameSystem) {
    return callback(gameSystem, *owner);
  }
};

} // namespace proc_world::game_objects
