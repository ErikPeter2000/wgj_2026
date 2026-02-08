#include "proc_world/core/input/input_handler_factory.h"

using namespace proc_world;
using namespace proc_world::input;

InputHandler InputHandlerFactory::createDefaultInputHandler() {
  std::vector<InputAxis> defaultAxes = {
      // Movement axes
      {
          .name = "Vertical",
          .positiveBinding = BooleanInputBinding{KEY::W, 1.0f},
          .negativeBinding = BooleanInputBinding{KEY::S, 1.0f},
          .sensitivity = 5.0f,
          .gravity = 3.0f,
          .deadZone = 0.01f,
          .min = -1.0f,
          .max = 1.0f,
      },
      {
          .name = "Horizontal",
          .positiveBinding = BooleanInputBinding{KEY::D, 1.0f},
          .negativeBinding = BooleanInputBinding{KEY::A, 1.0f},
          .sensitivity = 5.0f,
          .gravity = 3.0f,
          .deadZone = 0.01f,
          .min = -1.0f,
          .max = 1.0f,
      },
      {
          .name = "UpDown",
          .positiveBinding = BooleanInputBinding{KEY::E, 1.0f},
          .negativeBinding = BooleanInputBinding{KEY::Q, 1.0f},
          .sensitivity = 5.0f,
          .gravity = 3.0f,
          .deadZone = 0.01f,
          .min = -1.0f,
          .max = 1.0f,
      },
      {
          .name = "Jump",
          .positiveBinding = BooleanInputBinding{KEY::SPACE, 1.0f},
          .sensitivity = 10.0f,
          .gravity = 10.0f,
          .deadZone = 0.01f,
          .min = 0.0f,
          .max = 1.0f,
      },
      // Look axes (mouse movement)
      {
          .name = "LookHorizontal",
          .continuousBinding = ContinuousInputBinding{MOUSE_MOVE::MOVE_X, 0.1f},
          .sensitivity = 1.0f,
          .gravity = 3.0f,
          .deadZone = 0.0001f,
          .min = 0.0f,
          .max = 0.0f,
          .clamp = false,
      },
      {
          .name = "LookVertical",
          .continuousBinding = ContinuousInputBinding{MOUSE_MOVE::MOVE_Y, 0.1f},
          .sensitivity = 1.0f,
          .gravity = 3.0f,
          .deadZone = 0.0001f,
          .min = 0.0f,
          .max = 0.0f,
          .clamp = false,
      },
      {
          .name = "Run",
          .positiveBinding = BooleanInputBinding{KEY::LEFT_SHIFT, 1.0f},
          .sensitivity = 5.0f,
          .gravity = 3.0f,
          .deadZone = 0.01f,
          .min = 0.0f,
          .max = 1.0f,
      }};

  return InputHandler(defaultAxes);
}
