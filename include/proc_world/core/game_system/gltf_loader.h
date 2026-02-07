#pragma once

#include <string_view>
#include <tinygltf/tiny_gltf.h>
#include <vector>

#include "proc_world/core/game_objects/scene.h"
#include "proc_world/core/game_system/game_system.h"
#include "proc_world/core/graphics/material.h"
#include "proc_world/core/graphics/mesh.h"
#include "proc_world/core/graphics/shader.h"
#include "proc_world/core/utils/handle.h"
#include "proc_world/core/utils/result.h"

namespace proc_world::game_system {

/// @class GltfLoader
/// @brief Utility class for loading glTF 2.0 binary files.
///
/// Loads meshes, materials, and textures from a glTF binary file (.glb) into a RenderSystem.
/// The loaded assets are then used to create GameObjects in a new Scene.
///
class GltfLoader {
public:
  /// @brief Loads a glTF binary file and creates a Scene with the contained assets.
  /// @param filePath Path to the glTF binary file.
  /// @param renderSystem Reference to the RenderSystem where loaded asset data will be stored.
  /// @return Result containing the loaded Scene or an error message if loading fails.
  static utils::Result<game_objects::Scene> loadFromGltfBinary(std::string_view filePath,
                                                               game_system::GameSystem &renderSystem);

private:
  /// @brief Loads a texture from a glTF model given its index.
  /// @param model The glTF model containing the texture.
  /// @param textureIndex The index of the texture to load.
  /// @return Result containing the loaded Texture or an error message if loading fails.
  static utils::Result<graphics::Texture> loadTextureFromGltfModel(const tinygltf::Model &model,
                                                                   size_t textureIndex);

  /// @brief Loads a material from a glTF model given its index.
  /// @param model The glTF model containing the material.
  /// @param materialIndex The index of the material to load.
  /// @param textureIndexMap A mapping of texture indices to Texture handles for resolving material
  ///        textures.
  /// @param renderSystem Reference to the RenderSystem where loaded asset data will be stored.
  /// @param defaultShaderHandle Handle to a default Shader.
  /// @return Result containing the loaded Material or an error message if loading fails.
  static utils::Result<graphics::Material> loadMaterialFromGltfModel(const tinygltf::Model &model,
                                                                     size_t materialIndex,
                                                                     const std::vector<utils::Handle<graphics::Texture>> &textureIndexMap,
                                                                     game_system::GameSystem &renderSystem,
                                                                     utils::Handle<graphics::Shader> defaultShaderHandle);

  /// @brief Loads a material texture from a glTF material and texture info.
  ///
  /// The texture will be renamed to match the correct uniform depending on its type specified in
  /// the glTF material.
  ///
  /// @param gltfMaterial The glTF material containing the texture info.
  /// @param textureInfo The glTF texture info specifying which texture to load.
  /// @param textureIndexMap A mapping of texture indices to Texture handles for resolving the texture.
  /// @param renderSystem Reference to the RenderSystem where loaded asset data will be stored.
  /// @param material Reference to the Material where the loaded texture will be assigned.
  /// @param uniformName The name of the uniform in the shader to which the texture will be assigned.
  /// @return Result indicating success or failure of loading the material texture.
  static utils::Result<bool> loadMaterialTexture(const tinygltf::Material &gltfMaterial,
                                                 const tinygltf::TextureInfo &textureInfo,
                                                 const std::vector<utils::Handle<graphics::Texture>> &textureIndexMap,
                                                 game_system::GameSystem &renderSystem,
                                                 graphics::Material &material,
                                                 std::string_view uniformName);

  /// @brief Loads a mesh from a glTF model given a primitive.
  /// @param model The glTF model containing the primitive.
  /// @param primitive The glTF primitive containing the mesh data to load.
  /// @return Result containing the loaded Mesh or an error message if loading fails.
  static utils::Result<graphics::Mesh> loadMeshFromGltfPrimitive(const tinygltf::Model &model,
                                                                 const tinygltf::Primitive &primitive);

  /// @brief Retrieves a pointer to the float data of a glTF accessor.
  /// @param model The glTF model containing the accessor.
  /// @param accessor The glTF accessor specifying the data to retrieve.
  /// @return Pointer to the float data of the accessor, or nullptr if the accessor is invalid or
  ///         does not contain float data.
  static const float *getFloatAttribute(const tinygltf::Model &model,
                                        const tinygltf::Accessor &accessor);
};

}; // namespace proc_world::game_system
