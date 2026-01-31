#include "proc_world/core/graphics.h"

using namespace proc_world;

int main() {
  auto graphics = graphics::Graphics();

  graphics.init(800, 600, "DevAppWindow");

  while (!graphics.shouldClose()) {
    graphics.pollEvents();
    graphics.processInputs();
    graphics.prepareScenePass();
    graphics.swapBuffers();
  }

  return 0;
}
