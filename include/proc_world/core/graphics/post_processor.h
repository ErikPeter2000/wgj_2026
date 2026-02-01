#pragma once

#include "proc_world/core/graphics/material.h"
#include "proc_world/core/graphics/mesh.h"
#include "proc_world/core/utils/handle.h"

namespace proc_world::graphics {

/// @class PostProcessor
/// @brief Manages a post-processing effect.
///
/// References a material, mesh and frame buffer used for post-processing.
struct PostProcessor {
  bool enabled = false;                        ///< Indicates if post-processing is enabled.
  utils::Handle<Material> postProcessMaterial; ///< Handle to the post-processing material.
  utils::Handle<Mesh> postProcessMesh;         ///< Handle to the post-processing mesh (usually a screen quad).
  uint32_t postProcessFbo;                     ///< Framebuffer object ID for post-processing.
};
} // namespace proc_world::graphics
