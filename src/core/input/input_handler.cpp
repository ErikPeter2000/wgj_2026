#include "proc_world/core/input/input_handler.h"

#include <algorithm>

using namespace proc_world;
using namespace proc_world::input;

void InputHandler::update(float dt, const InputResponse &response) {
  // Clear just pressed states
  keyJustPressed.reset();
  mouseJustPressed.reset();

  // Helper to update boolean states
  auto updateBoolStates = [&](const std::vector<BooleanInput> &inputs, bool isPressed) {
    for (const auto &input : inputs) {
      if (std::holds_alternative<KEY>(input)) {
        size_t idx = static_cast<size_t>(std::get<KEY>(input));
        if (isPressed && !keyState[idx])
          keyJustPressed.set(idx);
        keyState.set(idx, isPressed);
      } else if (std::holds_alternative<MOUSE_BUTTON>(input)) {
        size_t idx = static_cast<size_t>(std::get<MOUSE_BUTTON>(input));
        if (isPressed && !mouseState[idx])
          mouseJustPressed.set(idx);
        mouseState.set(idx, isPressed);
      }
    }
  };

  updateBoolStates(response.pressed, true);
  updateBoolStates(response.released, false);

  // Update axes
  for (auto &[name, axis] : axes) {
    float target = 0.0f;
    bool active = false;

    // Accumulate target value from digital bindings
    if (axis.positiveBinding && isBooleanInputPressed(*axis.positiveBinding)) {
      target += axis.positiveBinding->scale;
      active = true;
    }
    if (axis.negativeBinding && isBooleanInputPressed(*axis.negativeBinding)) {
      target -= axis.negativeBinding->scale;
      active = true;
    }

    // Accumulate target value from continuous bindings
    if (axis.continuousBinding) {
      const auto &binding = *axis.continuousBinding;
      if (std::holds_alternative<MOUSE_MOVE>(binding.input)) {
        float delta = (std::get<MOUSE_MOVE>(binding.input) == MOUSE_MOVE::MOVE_X) ? response.mouseDeltaX : response.mouseDeltaY;
        float value = delta * binding.scale;
        target += value;
        if (std::abs(value) > 0.0f)
          active = true;
      }
    }

    axis.rawValue = axis.clamp ? std::clamp(target, axis.min, axis.max) : target;

    // Movement towards rawValue
    float speed = active ? axis.sensitivity : axis.gravity;
    if (speed > 0.0f) {
      float diff = axis.rawValue - axis.smoothedValue;
      float step = speed * dt;
      if (std::abs(diff) <= step) {
        axis.smoothedValue = axis.rawValue;
      } else {
        axis.smoothedValue += (diff > 0 ? 1.0f : -1.0f) * step;
      }
    }

    // Snap to zero if inactive and within deadzone
    if (!active && std::abs(axis.smoothedValue) < axis.deadZone) {
      axis.smoothedValue = 0.0f;
    }
  }
}

utils::Result<float> InputHandler::getAxisValue(const std::string &name) const {
  auto it = axes.find(name);
  if (it == axes.end()) {
    return utils::Result<float>(std::format("Axis '{}' not found", name));
  }
  return utils::Result<float>(it->second.smoothedValue);
}

utils::Result<float> InputHandler::getAxisRawValue(const std::string &name) const {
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
