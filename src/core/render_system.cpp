#include "proc_world/core/render_system.h"

using namespace proc_world;
using namespace proc_world::graphics;

utils::Result<void> RenderSystem::init(int width, int height, std::string_view title) {
  return graphics.init(width, height, title);
}
