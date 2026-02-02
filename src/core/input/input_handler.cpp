#include "proc_world/core/input/input_handler.h"

#include <algorithm>

using namespace proc_world;
using namespace proc_world::input;

void InputHandler::update(float dt, const InputResponse &response) {
  // Clear just pressed states
  keyJustPressed.reset();
  mouseJustPressed.reset();

  // Update key and mouse states
  for (const auto &input : response.pressed) {
    if (std::holds_alternative<KEY>(input)) {
      size_t idx = static_cast<size_t>(std::get<KEY>(input));
      if (!keyState[idx]) {
        keyJustPressed.set(idx, true);
      }
      keyState.set(idx, true);
    } else if (std::holds_alternative<MOUSE_BUTTON>(input)) {
      size_t idx = static_cast<size_t>(std::get<MOUSE_BUTTON>(input));
      if (!mouseState[idx]) {
        mouseJustPressed.set(idx, true);
      }
      mouseState.set(idx, true);
    }
  }
  for (const auto &input : response.released) {
    if (std::holds_alternative<KEY>(input)) {
      size_t idx = static_cast<size_t>(std::get<KEY>(input));
      keyState.set(idx, false);
    } else if (std::holds_alternative<MOUSE_BUTTON>(input)) {
      size_t idx = static_cast<size_t>(std::get<MOUSE_BUTTON>(input));
      mouseState.set(idx, false);
    }
  }

  // Update axes
  for (auto &[name, axis] : axes) {
    float targetValue = 0.0f;

    // Boolean input bindings
    if (axis.positiveBinding) {
      if (isBooleanInputPressed(axis.positiveBinding.value())) {
        targetValue = targetValue + axis.positiveBinding->scale;
      }
    }
    if (axis.negativeBinding) {
      if (isBooleanInputPressed(axis.negativeBinding.value())) {
        targetValue = targetValue - axis.negativeBinding->scale;
      }
    }

    // Clamp target value if clamping is enabled
    if (axis.clamp) {
      targetValue = std::clamp(targetValue, axis.min, axis.max);
    }

    // Continuous input binding
    if (axis.continuousBinding) {
      const auto &binding = axis.continuousBinding.value();
      float continuousValue = 0.0f;

      if (std::holds_alternative<MOUSE_MOVE>(binding.input)) {
        MOUSE_MOVE move = std::get<MOUSE_MOVE>(binding.input);
        if (move == MOUSE_MOVE::MOVE_X) {
          continuousValue = response.mouseDeltaX * binding.scale;
        } else if (move == MOUSE_MOVE::MOVE_Y) {
          continuousValue = response.mouseDeltaY * binding.scale;
        }
      }

      targetValue = targetValue + continuousValue;

      // Clamp after adding continuous input if clamping is enabled
      if (axis.clamp) {
        targetValue = std::clamp(targetValue, axis.min, axis.max);
      }
    }

    // Apply dead zone
    if (std::abs(targetValue) < axis.deadZone) {
      axis.rawValue = 0.0f;
      axis.smoothedValue = 0.0f;
    } else {

      // Smooth the value
      if (axis.smoothedValue < targetValue) {
        axis.smoothedValue += axis.sensitivity * dt;
        if (axis.smoothedValue > targetValue) {
          axis.smoothedValue = targetValue;
        }
      } else if (axis.smoothedValue > targetValue) {
        axis.smoothedValue -= axis.sensitivity * dt;
        if (axis.smoothedValue < targetValue) {
          axis.smoothedValue = targetValue;
        }
      }

      // Set raw value
      axis.rawValue = targetValue;
    }
  }
}

utils::Result<float> InputHandler::getAxis(const std::string &name) const {
  auto it = axes.find(name);
  if (it == axes.end()) {
    return utils::Result<float>(std::format("Axis '{}' not found", name));
  }
  return utils::Result<float>(it->second.smoothedValue);
}

utils::Result<float> InputHandler::getAxisRaw(const std::string &name) const {
  auto it = axes.find(name);
  if (it == axes.end()) {
    return utils::Result<float>(std::format("Axis '{}' not found", name));
  }
  return utils::Result<float>(it->second.rawValue);
}

utils::Result<void> InputHandler::addAxis(InputAxis &&axis) {
  if (axes.find(axis.name) != axes.end()) {
    return utils::Result<void>(std::format("Axis '{}' already exists", axis.name));
  }
  axes.emplace(axis.name, std::move(axis));
  return utils::Result<void>();
}

bool InputHandler::isBooleanInputPressed(const BooleanInputBinding &binding) const {
  if (std::holds_alternative<KEY>(binding.input)) {
    size_t idx = static_cast<size_t>(std::get<KEY>(binding.input));
    return keyState[idx];
  } else if (std::holds_alternative<MOUSE_BUTTON>(binding.input)) {
    size_t idx = static_cast<size_t>(std::get<MOUSE_BUTTON>(binding.input));
    return mouseState[idx];
  }
  return false;
}
