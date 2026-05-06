#pragma once

#ifndef GLAD_GL_H
#include <glad/glad.h>

#include <GLFW/glfw3.h>
#endif

#include "proc_world/core/input/enums.h"

namespace proc_world::graphics {

/// @brief Maps GLFW key codes to internal input::KEY enum values.
/// @param glfwKey The GLFW key code.
/// @return Corresponding input::KEY enum value.
inline input::KEY keyFromGlfw(int glfwKey) {
  // clang-format off
  switch (glfwKey) {
    case (GLFW_KEY_A): return input::KEY::A;
    case (GLFW_KEY_B): return input::KEY::B;
    case (GLFW_KEY_C): return input::KEY::C;
    case (GLFW_KEY_D): return input::KEY::D;
    case (GLFW_KEY_E): return input::KEY::E;
    case (GLFW_KEY_F): return input::KEY::F;
    case (GLFW_KEY_G): return input::KEY::G;
    case (GLFW_KEY_H): return input::KEY::H;
    case (GLFW_KEY_I): return input::KEY::I;
    case (GLFW_KEY_J): return input::KEY::J;
    case (GLFW_KEY_K): return input::KEY::K;
    case (GLFW_KEY_L): return input::KEY::L;
    case (GLFW_KEY_M): return input::KEY::M;
    case (GLFW_KEY_N): return input::KEY::N;
    case (GLFW_KEY_O): return input::KEY::O;
    case (GLFW_KEY_P): return input::KEY::P;
    case (GLFW_KEY_Q): return input::KEY::Q;
    case (GLFW_KEY_R): return input::KEY::R;
    case (GLFW_KEY_S): return input::KEY::S;
    case (GLFW_KEY_T): return input::KEY::T;
    case (GLFW_KEY_U): return input::KEY::U;
    case (GLFW_KEY_V): return input::KEY::V;
    case (GLFW_KEY_W): return input::KEY::W;
    case (GLFW_KEY_X): return input::KEY::X;
    case (GLFW_KEY_Y): return input::KEY::Y;
    case (GLFW_KEY_Z): return input::KEY::Z;
    case (GLFW_KEY_0): return input::KEY::NUM_0;
    case (GLFW_KEY_1): return input::KEY::NUM_1;
    case (GLFW_KEY_2): return input::KEY::NUM_2;
    case (GLFW_KEY_3): return input::KEY::NUM_3;
    case (GLFW_KEY_4): return input::KEY::NUM_4;
    case (GLFW_KEY_5): return input::KEY::NUM_5;
    case (GLFW_KEY_6): return input::KEY::NUM_6;
    case (GLFW_KEY_7): return input::KEY::NUM_7;
    case (GLFW_KEY_8): return input::KEY::NUM_8;
    case (GLFW_KEY_9): return input::KEY::NUM_9;
    case (GLFW_KEY_ESCAPE): return input::KEY::ESCAPE;
    case (GLFW_KEY_LEFT_CONTROL): return input::KEY::LEFT_CTRL;
    case (GLFW_KEY_LEFT_SHIFT): return input::KEY::LEFT_SHIFT;
    case (GLFW_KEY_LEFT_ALT): return input::KEY::LEFT_ALT;
    case (GLFW_KEY_RIGHT_CONTROL): return input::KEY::RIGHT_CTRL;
    case (GLFW_KEY_RIGHT_SHIFT): return input::KEY::RIGHT_SHIFT;
    case (GLFW_KEY_RIGHT_ALT): return input::KEY::RIGHT_ALT;
    case (GLFW_KEY_SPACE): return input::KEY::SPACE;
    case (GLFW_KEY_ENTER): return input::KEY::ENTER;
    case (GLFW_KEY_BACKSPACE): return input::KEY::BACKSPACE;
    case (GLFW_KEY_TAB): return input::KEY::TAB;
    case (GLFW_KEY_CAPS_LOCK): return input::KEY::CAPS_LOCK;
    case (GLFW_KEY_LEFT): return input::KEY::LEFT_ARROW;
    case (GLFW_KEY_RIGHT): return input::KEY::RIGHT_ARROW;
    case (GLFW_KEY_UP): return input::KEY::UP_ARROW;
    case (GLFW_KEY_DOWN): return input::KEY::DOWN_ARROW;
    default: return input::KEY::UNKNOWN;
  }
  // clang-format on
}

/// @brief Maps GLFW mouse button codes to internal input::MOUSE_BUTTON enum values.
/// @param glfwButton The GLFW mouse button code.
/// @return Corresponding input::MOUSE_BUTTON enum value.
inline input::MOUSE_BUTTON mouseButtonFromGlfw(int glfwButton) {
  // clang-format off
  switch (glfwButton) {
    case (GLFW_MOUSE_BUTTON_LEFT): return input::MOUSE_BUTTON::LEFT;
    case (GLFW_MOUSE_BUTTON_RIGHT): return input::MOUSE_BUTTON::RIGHT;
    case (GLFW_MOUSE_BUTTON_MIDDLE): return input::MOUSE_BUTTON::MIDDLE;
    default: return input::MOUSE_BUTTON::UNKNOWN;
  }
  // clang-format on
}

/// @brief Maps internal input::KEY enum values to GLFW key codes.
/// @param key The input::KEY enum value.
/// @return Corresponding GLFW key code.
inline int keyToGlfw(input::KEY key) {
  // clang-format off
  switch (key) {
    case input::KEY::A: return GLFW_KEY_A;
    case input::KEY::B: return GLFW_KEY_B;
    case input::KEY::C: return GLFW_KEY_C;
    case input::KEY::D: return GLFW_KEY_D;
    case input::KEY::E: return GLFW_KEY_E;
    case input::KEY::F: return GLFW_KEY_F;
    case input::KEY::G: return GLFW_KEY_G;
    case input::KEY::H: return GLFW_KEY_H;
    case input::KEY::I: return GLFW_KEY_I;
    case input::KEY::J: return GLFW_KEY_J;
    case input::KEY::K: return GLFW_KEY_K;
    case input::KEY::L: return GLFW_KEY_L;
    case input::KEY::M: return GLFW_KEY_M;
    case input::KEY::N: return GLFW_KEY_N;
    case input::KEY::O: return GLFW_KEY_O;
    case input::KEY::P: return GLFW_KEY_P;
    case input::KEY::Q: return GLFW_KEY_Q;
    case input::KEY::R: return GLFW_KEY_R;
    case input::KEY::S: return GLFW_KEY_S;
    case input::KEY::T: return GLFW_KEY_T;
    case input::KEY::U: return GLFW_KEY_U;
    case input::KEY::V: return GLFW_KEY_V;
    case input::KEY::W: return GLFW_KEY_W;
    case input::KEY::X: return GLFW_KEY_X;
    case input::KEY::Y: return GLFW_KEY_Y;
    case input::KEY::Z: return GLFW_KEY_Z;
    case input::KEY::NUM_0: return GLFW_KEY_0;
    case input::KEY::NUM_1: return GLFW_KEY_1;
    case input::KEY::NUM_2: return GLFW_KEY_2;
    case input::KEY::NUM_3: return GLFW_KEY_3;
    case input::KEY::NUM_4: return GLFW_KEY_4;
    case input::KEY::NUM_5: return GLFW_KEY_5;
    case input::KEY::NUM_6: return GLFW_KEY_6;
    case input::KEY::NUM_7: return GLFW_KEY_7;
    case input::KEY::NUM_8: return GLFW_KEY_8;
    case input::KEY::NUM_9: return GLFW_KEY_9;
    case input::KEY::ESCAPE: return GLFW_KEY_ESCAPE;
    case input::KEY::LEFT_CTRL: return GLFW_KEY_LEFT_CONTROL;
    case input::KEY::LEFT_SHIFT: return GLFW_KEY_LEFT_SHIFT;
    case input::KEY::LEFT_ALT: return GLFW_KEY_LEFT_ALT;
    case input::KEY::RIGHT_CTRL: return GLFW_KEY_RIGHT_CONTROL;
    case input::KEY::RIGHT_SHIFT: return GLFW_KEY_RIGHT_SHIFT;
    case input::KEY::RIGHT_ALT: return GLFW_KEY_RIGHT_ALT;
    case input::KEY::SPACE: return GLFW_KEY_SPACE;
    case input::KEY::ENTER: return GLFW_KEY_ENTER;
    case input::KEY::BACKSPACE: return GLFW_KEY_BACKSPACE;
    case input::KEY::TAB: return GLFW_KEY_TAB;
    case input::KEY::CAPS_LOCK: return GLFW_KEY_CAPS_LOCK;
    case input::KEY::LEFT_ARROW: return GLFW_KEY_LEFT;
    case input::KEY::RIGHT_ARROW: return GLFW_KEY_RIGHT;
    case input::KEY::UP_ARROW: return GLFW_KEY_UP;
    case input::KEY::DOWN_ARROW: return GLFW_KEY_DOWN;
    default: return GLFW_KEY_UNKNOWN;
  }
  // clang-format on
}

/// @brief Maps internal input::MOUSE_BUTTON enum values to GLFW mouse button codes.
/// @param button The input::MOUSE_BUTTON enum value.
/// @return Corresponding GLFW mouse button code.
inline int mouseButtonToGlfw(input::MOUSE_BUTTON button) {
  // clang-format off
  switch (button) {
    case input::MOUSE_BUTTON::LEFT: return GLFW_MOUSE_BUTTON_LEFT;
    case input::MOUSE_BUTTON::RIGHT: return GLFW_MOUSE_BUTTON_RIGHT;
    case input::MOUSE_BUTTON::MIDDLE: return GLFW_MOUSE_BUTTON_MIDDLE;
    default: return GLFW_KEY_UNKNOWN;
  }
  // clang-format on
}

} // namespace proc_world::graphics
