#pragma once

#include "proc_world/core/input/input_handler.h"

namespace proc_world::input {

/// @class InputHandlerFactory
/// @brief Factory class for creating InputHandler instances.
class InputHandlerFactory {
public:
  static proc_world::input::InputHandler createDefaultInputHandler();
};

} // namespace proc_world::input
