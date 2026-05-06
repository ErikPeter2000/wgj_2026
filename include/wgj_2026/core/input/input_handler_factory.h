#pragma once

#include "proc_world/core/input/input_handler.h"

namespace proc_world::input {

/// @class InputHandlerFactory
/// @brief Factory class for creating InputHandler instances.
class InputHandlerFactory {
public:
  /// @brief Creates a default InputHandler with common input axes configured.
  ///
  /// Defines:
  ///  - Movement axes: "Vertical", "Horizontal", "UpDown", "Jump"
  ///  - Look axes: "LookHorizontal", "LookVertical"
  ///
  /// @return The created InputHandler instance.
  static proc_world::input::InputHandler createDefaultInputHandler();
};

} // namespace proc_world::input
