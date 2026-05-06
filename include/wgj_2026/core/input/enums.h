#pragma once

#include <cstddef>

namespace proc_world::input {

/// @enum KEY
/// @brief Enum representing keyboard keys, recognised by the input system.
enum class KEY : size_t {
  // clang-format off
  UNKNOWN, A, B, C, D, E, F, G, H, I, J, K, L, M, N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
  NUM_0, NUM_1, NUM_2, NUM_3, NUM_4, NUM_5, NUM_6, NUM_7, NUM_8, NUM_9,
  ESCAPE, LEFT_CTRL, LEFT_SHIFT, LEFT_ALT, RIGHT_CTRL, RIGHT_SHIFT, RIGHT_ALT,
  SPACE, ENTER, BACKSPACE, TAB, CAPS_LOCK,
  LEFT_ARROW, RIGHT_ARROW, UP_ARROW, DOWN_ARROW
  // clang-format on
};

constexpr size_t KEY_FIRST = static_cast<size_t>(KEY::UNKNOWN);
constexpr size_t KEY_LAST = static_cast<size_t>(KEY::DOWN_ARROW);
constexpr size_t KEY_COUNT = KEY_LAST - KEY_FIRST + 1;

/// @enum MOUSE_BUTTON
/// @brief Enum representing mouse buttons, recognised by the input system.
enum class MOUSE_BUTTON : size_t {
  // clang-format off
  UNKNOWN,
  LEFT, RIGHT, MIDDLE
  // clang-format on
};

constexpr size_t MOUSE_BUTTON_FIRST = static_cast<size_t>(MOUSE_BUTTON::UNKNOWN);
constexpr size_t MOUSE_BUTTON_LAST = static_cast<size_t>(MOUSE_BUTTON::MIDDLE);
constexpr size_t MOUSE_BUTTON_COUNT = MOUSE_BUTTON_LAST - MOUSE_BUTTON_FIRST + 1;

/// @enum MOUSE_MOVE
/// @brief Enum representing mouse movement axes.
enum class MOUSE_MOVE : size_t {
  MOVE_X,
  MOVE_Y
};

} // namespace proc_world::input
