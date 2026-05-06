#pragma once

#include <vector>

#include "proc_world/core/game_objects/component.h"
#include "proc_world/core/graphics/material.h"
#include "proc_world/core/graphics/mesh.h"
#include "proc_world/core/utils/handle.h"

namespace proc_world::game_objects {

/// @class MeshRenderer
/// @brief Component for rendering a mesh with a material.
class MeshRenderer : public Component {
public:
  std::vector<utils::Handle<graphics::Mesh>> meshes; ///< Handle to the meshes to be rendered.
  utils::Handle<graphics::Material> material;        ///< Handle to the material used for rendering.

  /// @brief Constructs a MeshRenderer with no meshes nor material.
  MeshRenderer(GameObject *owner) : Component(owner) {}

  /// @brief Constructs a MeshRenderer with given meshes and material.
  /// @param meshes Vector of mesh handles.
  /// @param materialHandle Material handle.
  MeshRenderer(GameObject *owner,
               std::vector<utils::Handle<graphics::Mesh>> &&mesheHandles,
               utils::Handle<graphics::Material> materialHandle)
      : Component(owner), meshes(std::move(mesheHandles)), material(materialHandle) {}

  /// @brief Constructs a MeshRenderer with a single mesh and material.
  /// @param meshHandle Mesh handle.
  /// @param materialHandle Material handle.
  MeshRenderer(GameObject *owner,
               utils::Handle<graphics::Mesh> meshHandle,
               utils::Handle<graphics::Material> materialHandle)
      : Component(owner), meshes({meshHandle}), material(materialHandle) {}

  /// @brief Adds a mesh handle to the renderer.
  /// @param meshHandle Mesh handle to add.
  inline void addMesh(const utils::Handle<graphics::Mesh> &meshHandle) { meshes.push_back(meshHandle); }
};

} // namespace proc_world::game_objects
