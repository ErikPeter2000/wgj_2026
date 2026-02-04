#pragma once

#include <string_view>
#include <tinygltf/tiny_gltf.h>
#include <vector>

#include "proc_world/core/game_objects/scene.h"
#include "proc_world/core/graphics/material.h"
#include "proc_world/core/graphics/mesh.h"
#include "proc_world/core/graphics/render_system.h"
#include "proc_world/core/graphics/shader.h"
#include "proc_world/core/utils/handle.h"
#include "proc_world/core/utils/result.h"

namespace proc_world::graphics {

class GltfLoader {
public:
  static utils::Result<game_objects::Scene> loadFromGltfBinary(std::string_view filePath, RenderSystem &renderSystem);

private:
  static utils::Result<Texture> loadTextureFromGltfModel(const tinygltf::Model &model, size_t textureIndex);
  static utils::Result<Material> loadMaterialFromGltfModel(const tinygltf::Model &model,
                                                           size_t materialIndex,
                                                           const std::vector<utils::Handle<Texture>> &textureIndexMap,
                                                           RenderSystem &renderSystem,
                                                           utils::Handle<Shader> defaultShaderHandle);

  static utils::Result<bool> loadMaterialTexture(const tinygltf::Material &gltfMaterial,
                                                 const tinygltf::TextureInfo &textureInfo,
                                                 const std::vector<utils::Handle<Texture>> &textureIndexMap,
                                                 RenderSystem &renderSystem,
                                                 Material &material,
                                                 std::string_view uniformName);

  static utils::Result<Mesh> loadMeshFromGltfPrimitive(const tinygltf::Model &model,
                                                       const tinygltf::Primitive &primitive);

  static const float *getFloatAttribute(const tinygltf::Model &model,
                                        const tinygltf::Accessor &accessor);
};

}; // namespace proc_world::graphics
