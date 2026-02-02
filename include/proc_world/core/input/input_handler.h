#pragma once

#include <bitset>
#include <optional>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

#include "proc_world/core/input/enums.h"
#include "proc_world/core/utils/result.h"

namespace proc_world::input {

/// Boolean inputs: keys and mouse buttons
using BooleanInput = std::variant<KEY, MOUSE_BUTTON>;

/// Continuous (analog) inputs: mouse movement axes
using ContinuousInput = std::variant<MOUSE_MOVE>;

/// @struct BooleanInputBinding
/// @brief Represents a binding of a boolean input (key or mouse button) with a scale factor
struct BooleanInputBinding {
  BooleanInput input;
  float scale;
};

/// @struct ContinuousInputBinding
/// @brief Represents a binding of a continuous input (e.g., mouse axis) with a scale factor
struct ContinuousInputBinding {
  ContinuousInput input;
  float scale;
};

/// @struct InputAxis
/// @brief Represents an input axis that can be driven by boolean or continuous inputs
struct InputAxis {
  std::string name; ///< Name of the axis

  // Boolean input bindings (for discrete inputs like keys)
  std::optional<BooleanInputBinding> positiveBinding; ///< Positive boolean input binding
  std::optional<BooleanInputBinding> negativeBinding; ///< Negative boolean input binding

  // Continuous input binding (for analog inputs like mouse movement)
  std::optional<ContinuousInputBinding> continuousBinding; ///< Continuous input binding

  float sensitivity = 5.0f; ///< Sensitivity of the axis, controlling response to pressed inputs.
  float gravity = 5.0f;     ///< Gravity of the axis, controlling return to neutral when no input is pressed.
  float deadZone = 0.001f;  ///< Dead zone threshold below which input is ignored.
  float min = -1.0f;        ///< Minimum value of the axis.
  float max = 1.0f;         ///< Maximum value of the axis.
  bool clamp = true;        ///< Whether to clamp the axis value to [min, max] range.

  float rawValue = 0.0f;      ///< Raw value of the axis before smoothing.
  float smoothedValue = 0.0f; ///< Smoothed value of the axis after applying sensitivity and gravity.
};

/// @struct InputResponse
/// @brief Represents the response of input processing.
/// Describes pressed/released boolean inputs and continuous input values.
struct InputResponse {
  std::vector<BooleanInput> pressed;  ///< Boolean inputs that were pressed.
  std::vector<BooleanInput> released; ///< Boolean inputs that were released.

  // Continuous input values (mouse movement, etc.)
  float mouseDeltaX = 0.0f; ///< Mouse X-axis delta since last frame.
  float mouseDeltaY = 0.0f; ///< Mouse Y-axis delta since last frame.
};

/// @class InputHandler
class InputHandler {
  friend class InputHandlerFactory;

public:
  /// @brief Constructor.
  /// @param initialAxes Optional initial set of input axes.
  InputHandler(const std::vector<InputAxis> &initialAxes = {}) {
    for (auto &axis : initialAxes) {
      axes[axis.name] = std::move(axis);
    }
  }

  /// @brief Updates the input handler state based on the input response.
  /// @param deltaTime Delta time since the last update.
  /// @param response Input response containing pressed and released inputs.
  void update(float deltaTime, const InputResponse &response);

  /// @brief gets the value of the specified input axis.
  utils::Result<float> getAxis(const std::string &name) const;

  utils::Result<float> getAxisRaw(const std::string &name) const;

  /// @brief Adds a new input axis to the handler.
  /// @param axis The input axis to add.
  utils::Result<void> addAxis(InputAxis &&axis);

  /// @brief Gets whether the specified key or mouse button is currently pressed.
  /// @param key The key to check.
  /// @return True if the key is pressed, false otherwise.
  inline bool getKeyDown(KEY key) const { return keyState[static_cast<size_t>(key)]; }

  /// @brief Gets whether the specified mouse button is currently pressed.
  /// @param button The mouse button to check.
  /// @return True if the mouse button is pressed, false otherwise.
  inline bool getMouseButtonDown(MOUSE_BUTTON button) const { return mouseState[static_cast<size_t>(button)]; }

  /// @brief Gets whether the specified key or mouse button was just pressed in the current frame.
  /// @param key The key to check.
  /// @return True if the key was just pressed, false otherwise.
  inline bool getKey(KEY key) const { return keyJustPressed[static_cast<size_t>(key)]; }

  /// @brief Gets whether the specified mouse button was just pressed in the current frame.
  /// @param button The mouse button to check.
  /// @return True if the mouse button was just pressed, false otherwise.
  inline bool getMouseButton(MOUSE_BUTTON button) const { return mouseJustPressed[static_cast<size_t>(button)]; }

private:
  /// @brief Checks if the specified boolean input binding is currently pressed.
  /// @param binding The boolean input binding to check.
  /// @return True if the input binding is pressed, false otherwise.
  bool isBooleanInputPressed(const BooleanInputBinding &binding) const;

  std::bitset<KEY_COUNT> keyState;                  ///< Current state of keys.
  std::bitset<KEY_COUNT> keyJustPressed;            ///< Keys that were just pressed.
  std::bitset<MOUSE_BUTTON_COUNT> mouseState;       ///< Current state of mouse buttons.
  std::bitset<MOUSE_BUTTON_COUNT> mouseJustPressed; ///< Mouse buttons that were just pressed.
  std::unordered_map<std::string, InputAxis> axes;  ///< Map of input axes by name.
};

} // namespace proc_world::input
