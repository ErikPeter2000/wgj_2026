#include "proc_world/core/graphics.h"
#include "proc_world/core/mesh_factory.h"

using namespace proc_world;

int main() {
  auto graphics = graphics::Graphics();

  graphics.init(800, 600, "DevAppWindow").unwrap();

  auto mesh = mesh::MeshFactory::createQuadMesh().unwrap();

  while (!graphics.shouldClose()) {
    graphics.pollEvents().unwrap();
    graphics.processInputs().unwrap();
    graphics.prepareScenePass().unwrap();
    mesh->draw().unwrap();
    graphics.swapBuffers().unwrap();
  }

  return 0;
}
