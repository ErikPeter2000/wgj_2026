#pragma once

#include "wgj_2026/core/input/input_handler.h"

namespace wgj_2026::input {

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
  static wgj_2026::input::InputHandler createDefaultInputHandler();
};

} // namespace wgj_2026::input
