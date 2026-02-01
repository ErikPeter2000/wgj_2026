#pragma once

#include "proc_world/core/material.h"
#include "proc_world/core/mesh.h"
#include "proc_world/core/utils/handle.h"

namespace proc_world::graphics {

class PostProcessor {
public:
  bool enabled = false;
  utils::Handle<Material> postProcessMaterial;
  utils::Handle<Mesh> postProcessMesh;
  uint32_t postProcessFbo;
};
} // namespace proc_world::graphics
