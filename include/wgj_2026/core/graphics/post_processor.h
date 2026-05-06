#pragma once

#include "wgj_2026/core/graphics/material.h"
#include "wgj_2026/core/graphics/mesh.h"
#include "wgj_2026/core/utils/handle.h"

namespace wgj_2026::graphics {

/// @class PostProcessor
/// @brief Manages a post-processing effect.
///
/// References a material, mesh and frame buffer used for post-processing.
///
struct PostProcessor {
  bool enabled = false;                        ///< Indicates if post-processing is enabled.
  utils::Handle<Material> postProcessMaterial; ///< Handle to the post-processing material.
  utils::Handle<Mesh> postProcessMesh;         ///< Handle to the post-processing mesh.
  uint32_t postProcessFbo;                     ///< Framebuffer object ID for post-processing.
};
} // namespace wgj_2026::graphics
