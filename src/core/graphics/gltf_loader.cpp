#include "wgj_2026/core/game_system/gltf_loader.h"

#include <glm/glm.hpp>
#include <stdint.h>
#include <string>
#include <unordered_map>

#include "wgj_2026/core/graphics/mesh_factory.h"
#include "wgj_2026/core/graphics/texture_factory.h"
#include "wgj_2026/core/physics/physics_factory.h"

#include "wgj_2026/core/game_objects/component.h"
#include "wgj_2026/core/game_objects/game_object.h"
#include "wgj_2026/core/game_objects/light.h"
#include "wgj_2026/core/game_objects/mesh_renderer.h"
#include "wgj_2026/core/game_objects/rigid_body.h"

using namespace wgj_2026;
using namespace wgj_2026::graphics;
using namespace wgj_2026::game_system;

const char *BASE_COLOR_TEXTURE_UNIFORM = "baseColorTexture";
const char *BASE_COLOR_UNIFORM = "baseColor";
const char *HAS_BASE_COLOR_TEXTURE_UNIFORM = "hasBaseColorTexture";
const char *METALLIC_ROUGHNESS_TEXTURE_UNIFORM = "metallicRoughnessTexture";
const char *METALLIC_FACTOR_UNIFORM = "metallicFactor";
const char *HAS_METALLIC_ROUGHNESS_TEXTURE_UNIFORM = "hasMetallicRoughnessTexture";
const char *NORMAL_TEXTURE_UNIFORM = "normalTexture";
const char *HAS_NORMAL_TEXTURE_UNIFORM = "hasNormalTexture";
const char *ROUGHNESS_FACTOR_UNIFORM = "roughnessFactor";
const char *LIT_SHADER_NAME = "lit";
const char *LIT_TRIPLANAR_SHADER_NAME = "lit_triplanar";
const int FLOATS_PER_VERTEX = 14;                   // POSITION 3 | UV 2 | NORMAL 3 | TANGENT 3 | BITANGENT 3
const glm::vec3 ERROR_BASE_COLOR(1.0f, 0.0f, 1.0f); // Magenta for missing base color

const float DEFAULT_LIGHT_RANGE = 10.0f;

utils::Result<game_objects::Scene> GltfLoader::loadFromGltfBinary(std::string_view filePath, GameSystem &renderSystem) {
  tinygltf::TinyGLTF loader;
  tinygltf::Model model;
  std::string err;
  std::string warn;

  bool ret = loader.LoadBinaryFromFile(&model, &err, &warn, std::string(filePath));
  if (!warn.empty()) {
    // TODO: report warnings.
  }
  if (!err.empty()) {
    return utils::Result<game_objects::Scene>("Failed to load glTF file: " + err);
  }
  if (!ret) {
    return utils::Result<game_objects::Scene>("Failed to parse glTF file.");
  }

  game_objects::Scene scene;

  // Load textures
  std::vector<utils::Handle<Texture>> textureIndexMap;
  textureIndexMap.resize(model.textures.size());
  for (size_t i = 0; i < model.textures.size(); ++i) {
    auto textureResult = loadTextureFromGltfModel(model, i);
    PROPAGATE_ERROR_REF(textureResult);
    auto texture = textureResult.value();
    auto handle = renderSystem.textureStore.add(std::move(texture));
    textureIndexMap[i] = handle;
  }

  // Load materials
  std::vector<utils::Handle<Material>> materialIndexMap;
  materialIndexMap.resize(model.materials.size());
  for (size_t i = 0; i < model.materials.size(); ++i) {
    auto materialResult = loadMaterialFromGltfModel(model, i, textureIndexMap, renderSystem, /*defaultShaderHandle=*/{});
    PROPAGATE_ERROR_REF(materialResult);
    auto material = materialResult.value();
    materialIndexMap[i] = renderSystem.materialStore.add(std::move(material));
  }

  // Load meshes
  std::vector<std::vector<utils::Handle<Mesh>>> meshIndexMap;
  meshIndexMap.resize(model.meshes.size());
  for (size_t i = 0; i < model.meshes.size(); ++i) {
    const tinygltf::Mesh &gltfMesh = model.meshes[i];
    meshIndexMap[i].resize(gltfMesh.primitives.size());
    for (size_t j = 0; j < gltfMesh.primitives.size(); ++j) {
      const tinygltf::Primitive &gltfPrimitive = gltfMesh.primitives[j];
      auto meshResult = loadMeshFromGltfPrimitive(model, gltfPrimitive);
      PROPAGATE_ERROR_REF(meshResult);
      auto mesh = meshResult.value();
      auto handle = renderSystem.meshStore.add(std::move(mesh));
      meshIndexMap[i][j] = handle;
    }
  }

  // Load game objects
  for (size_t i = 0; i < model.nodes.size(); ++i) {
    const tinygltf::Node &node = model.nodes[i];

    game_objects::GameObject gameObject(node.name);

    // Parse the GameObject transform
    if (!node.matrix.empty()) {
      // Transform is stored as a matrix
      gameObject.transform = game_objects::Transform::fromMatrix(node.matrix);
    } else {
      // Transform is stored as separate translation, rotation, and scale components
      if (!node.translation.empty())
        gameObject.transform.position = glm::vec3(
            node.translation[0],
            node.translation[1],
            node.translation[2]);

      if (!node.rotation.empty())
        gameObject.transform.rotation = glm::quat(
            node.rotation[3],
            node.rotation[0],
            node.rotation[1],
            node.rotation[2]);

      if (!node.scale.empty())
        gameObject.transform.scale = glm::vec3(
            node.scale[0],
            node.scale[1],
            node.scale[2]);
    }

    // Parse mesh component
    if (node.mesh >= 0) {
      // Check the node has mesh primatives and a material
      if (model.meshes[node.mesh].primitives.empty()) {
        return utils::Result<game_objects::Scene>(std::format("Mesh at index {} has no primitives.", node.mesh));
      }
      if (model.meshes[node.mesh].primitives[0].material < 0) {
        return utils::Result<game_objects::Scene>(std::format("Mesh at index {} has no material assigned to its first primitive.", node.mesh));
      }

      // Material is the first material of the first primitive
      size_t materialIndex = model.meshes[node.mesh].primitives[0].material;
      utils::Handle<Material> material = materialIndexMap[materialIndex];

      std::vector<utils::Handle<Mesh>> meshes;
      for (const utils::Handle<Mesh> &meshHandle : meshIndexMap[node.mesh]) {
        meshes.push_back(meshHandle);
      }

      auto addComponentResult = gameObject.addComponent<game_objects::MeshRenderer>(std::move(meshes), material);
      PROPAGATE_ERROR(addComponentResult);
    }

    // Parse light component
    if (node.light >= 0) {
      if (static_cast<size_t>(node.light) < model.lights.size()) {
        const tinygltf::Light &gltfLight = model.lights[node.light];
        glm::vec3 color(1.0f);
        if (gltfLight.color.size() >= 3) {
          color = glm::vec3(static_cast<float>(gltfLight.color[0]),
                            static_cast<float>(gltfLight.color[1]),
                            static_cast<float>(gltfLight.color[2]));
        }
        float intensity = static_cast<float>(gltfLight.intensity);
        float range = static_cast<float>(gltfLight.range);
        if (range <= 0.0f) {
          range = DEFAULT_LIGHT_RANGE;
        }

        if (gltfLight.type == "point") {
          auto addComponentResult = gameObject.addComponent<game_objects::Light>(game_objects::Light::Type::Point, color, intensity, range);
          PROPAGATE_ERROR(addComponentResult);
        } else if (gltfLight.type == "spot") {
          float innerAngle = glm::degrees(static_cast<float>(gltfLight.spot.innerConeAngle));
          float outerAngle = glm::degrees(static_cast<float>(gltfLight.spot.outerConeAngle));
          auto addComponentResult = gameObject.addComponent<game_objects::Light>(game_objects::Light::Type::Spot, color, intensity, range, innerAngle, outerAngle);
          PROPAGATE_ERROR(addComponentResult);
        }
      }
    }

    // Parse physics component
    bool hasPhysics = node.extras.Has("physics");
    if (hasPhysics && renderSystem.physicsWorld) {
      const tinygltf::Value &physicsValue = node.extras.Get("physics");
      const tinygltf::Value &colliderValue = node.extras.Get("physics_collider");
      if (physicsValue.Get<bool>() && colliderValue.IsString()) {
        // Create physics object based on collider type
        auto isStatic = node.extras.Has("physics_static") && node.extras.Get("physics_static").Get<bool>();

        std::string colliderType = colliderValue.Get<std::string>();

        // Create the physics object based on a lambda
        utils::Result<physics::PhysicsObject> physicsObjectResult = [&] {
          if (colliderType == "box") {
            auto dimensions = node.extras.Get("physics_box_dim");
            if (!dimensions.IsArray() || dimensions.ArrayLen() < 3) {
              return utils::Result<physics::PhysicsObject>("Box collider requires 'physics_box_dim' array of at least 3 floats.");
            }
            auto width = static_cast<float>(dimensions.Get(0).Get<double>());
            auto height = static_cast<float>(dimensions.Get(1).Get<double>());
            auto depth = static_cast<float>(dimensions.Get(2).Get<double>());
            return physics::PhysicsFactory::createBoxPhysicsObject(width, height, depth, 1.0f, gameObject.transform, isStatic);
          } else if (colliderType == "sphere") {
            return physics::PhysicsFactory::createSpherePhysicsObject(0.5f, 1.0f, gameObject.transform, isStatic);
          } else if (colliderType == "capsule") {
            return physics::PhysicsFactory::createCapsulePhysicsObject(0.5f, 1.0f, 1.0f, gameObject.transform, isStatic);
          } else if (colliderType == "mesh") {
            std::vector<Mesh *> meshes;
            meshes.reserve(meshIndexMap[node.mesh].size());
            for (const utils::Handle<Mesh> &meshHandle : meshIndexMap[node.mesh]) {
              auto meshResult = renderSystem.meshStore.get(meshHandle);
              if (meshResult.hasError()) {
                return utils::Result<physics::PhysicsObject>(meshResult.error());
              }
              meshes.push_back(meshResult.value());
            }
            return physics::PhysicsFactory::createStaticMeshPhysicsObject(meshes, "POSITION", gameObject.transform);
          } else {
            return utils::Result<physics::PhysicsObject>("Unsupported collider type: " + colliderType);
          }
        }();
        PROPAGATE_ERROR_REF(physicsObjectResult);

        // Register physics object with physics system
        auto physicsObjectHandleResult = (*renderSystem.physicsWorld)->addPhysicsObject(physicsObjectResult.value());
        PROPAGATE_ERROR(physicsObjectHandleResult);
        auto physicsObjectHandle = physicsObjectHandleResult.value();

        // Add physics component to game object if not static
        if (colliderType != "mesh" && !isStatic) {
          auto addComponentResult = gameObject.addComponent<game_objects::RigidBody>(physicsObjectHandle);
          PROPAGATE_ERROR(addComponentResult);
        }
      }
    }

    // Set active state
    if (node.extras.Has("active")) {
      gameObject.setActive(node.extras.Get("active").Get<bool>());
    }

    PROPAGATE_ERROR(scene.addGameObject(std::move(gameObject)));
  }

  return utils::Result<game_objects::Scene>(std::move(scene));
}

utils::Result<Texture> GltfLoader::loadTextureFromGltfModel(const tinygltf::Model &model, size_t textureIndex) {
  if (textureIndex >= model.textures.size()) {
    return utils::Result<Texture>("Texture index out of bounds.");
  }

  const tinygltf::Texture &gltfTexture = model.textures[textureIndex];
  if (gltfTexture.source >= model.images.size()) {
    return utils::Result<Texture>("Texture source index out of bounds.");
  }

  const tinygltf::Image &image = model.images[gltfTexture.source];

  TextureType type = (image.component == 3) ? TextureType::RGB : TextureType::RGBA;
  return TextureFactory::loadFromMemory(image.image.data(), image.width, image.height, image.component, gltfTexture.name, true);
}

utils::Result<Material> GltfLoader::loadMaterialFromGltfModel(const tinygltf::Model &model,
                                                              size_t materialIndex,
                                                              const std::vector<utils::Handle<Texture>> &textureIndexMap,
                                                              GameSystem &renderSystem,
                                                              utils::Handle<Shader> defaultShaderHandle) {
  if (materialIndex >= model.materials.size()) {
    return utils::Result<Material>("Material index out of bounds.");
  }

  const tinygltf::Material &gltfMaterial = model.materials[materialIndex];

  Material material;
  material.shader = defaultShaderHandle;

  // Set default base color
  glm::vec3 baseColor(1.0f);
  const auto &baseColorFactor = gltfMaterial.pbrMetallicRoughness.baseColorFactor;
  if (baseColorFactor.size() >= 3) {
    baseColor = glm::vec3(baseColorFactor[0], baseColorFactor[1], baseColorFactor[2]);
  }
  material.uniformValues[BASE_COLOR_UNIFORM] = baseColor;

  // Set metallic and roughness factors
  material.uniformValues[METALLIC_FACTOR_UNIFORM] = static_cast<float>(gltfMaterial.pbrMetallicRoughness.metallicFactor);
  material.uniformValues[ROUGHNESS_FACTOR_UNIFORM] = static_cast<float>(gltfMaterial.pbrMetallicRoughness.roughnessFactor);

  // Load textures for the material
  auto baseColorTextureResult = loadMaterialTexture(gltfMaterial, gltfMaterial.pbrMetallicRoughness.baseColorTexture, textureIndexMap, renderSystem, material, BASE_COLOR_TEXTURE_UNIFORM);
  PROPAGATE_ERROR_REF(baseColorTextureResult);
  material.uniformValues[HAS_BASE_COLOR_TEXTURE_UNIFORM] = baseColorTextureResult.value();

  auto metallicRoughnessTextureResult = loadMaterialTexture(gltfMaterial, gltfMaterial.pbrMetallicRoughness.metallicRoughnessTexture, textureIndexMap, renderSystem, material, METALLIC_ROUGHNESS_TEXTURE_UNIFORM);
  PROPAGATE_ERROR_REF(metallicRoughnessTextureResult);
  material.uniformValues[HAS_METALLIC_ROUGHNESS_TEXTURE_UNIFORM] = metallicRoughnessTextureResult.value();

  // tinygltf::NormalTextureInfo lacks some fields from TextureInfo but has index.
  tinygltf::TextureInfo normalTextureInfo;
  normalTextureInfo.index = gltfMaterial.normalTexture.index;
  normalTextureInfo.texCoord = gltfMaterial.normalTexture.texCoord;
  auto normalTextureResult = loadMaterialTexture(gltfMaterial, normalTextureInfo, textureIndexMap, renderSystem, material, NORMAL_TEXTURE_UNIFORM);
  PROPAGATE_ERROR_REF(normalTextureResult);
  material.uniformValues[HAS_NORMAL_TEXTURE_UNIFORM] = normalTextureResult.value();

  // Check for triplanar property in extras
  bool useTriplanar = false;
  if (gltfMaterial.extras.Has("triplanar") && gltfMaterial.extras.Get("triplanar").IsBool()) {
    useTriplanar = gltfMaterial.extras.Get("triplanar").Get<bool>();
  }

  // Select appropriate shader based on triplanar property
  const char *shaderName = useTriplanar ? LIT_TRIPLANAR_SHADER_NAME : LIT_SHADER_NAME;
  auto shaderHandleResult = renderSystem.getShaderHandle(shaderName);
  if (!shaderHandleResult.hasError()) {
    material.shader = shaderHandleResult.value();
  }

  return utils::Result<Material>(std::move(material));
}

utils::Result<bool> GltfLoader::loadMaterialTexture(
    const tinygltf::Material &gltfMaterial,
    const tinygltf::TextureInfo &textureInfo,
    const std::vector<utils::Handle<Texture>> &textureIndexMap,
    GameSystem &renderSystem,
    Material &material,
    std::string_view uniformName) {
  // Check if texture index is valid
  if (textureInfo.index < 0 || textureInfo.index >= static_cast<int>(textureIndexMap.size())) {
    return false;
  }
  size_t textureIndex = static_cast<size_t>(textureInfo.index);

  // Load the texture
  auto textureHandle = textureIndexMap[textureIndex];
  if (!textureHandle.isValid()) {
    return false;
  }

  // Retrieve the texture
  auto textureResult = renderSystem.textureStore.get(textureHandle);
  if (textureResult.hasError()) {
    return utils::Result<bool>(textureResult.error());
  }
  auto texture = textureResult.value();

  // Assign the uniform name and add to material
  texture->name = uniformName;
  material.textures.push_back(textureHandle);

  return true;
}

utils::Result<Mesh> GltfLoader::loadMeshFromGltfPrimitive(const tinygltf::Model &model,
                                                          const tinygltf::Primitive &primitive) {
  // Retrieve accessors for required attributes
  size_t positionAttrIndex = primitive.attributes.at("POSITION");
  size_t uvAttrIndex = primitive.attributes.at("TEXCOORD_0");
  size_t normalAttrIndex = primitive.attributes.at("NORMAL");
  size_t tangentAttrIndex = primitive.attributes.at("TANGENT");

  if (positionAttrIndex >= model.accessors.size() ||
      uvAttrIndex >= model.accessors.size() ||
      normalAttrIndex >= model.accessors.size() ||
      tangentAttrIndex >= model.accessors.size()) {
    return utils::Result<Mesh>("One or more required attributes (POSITION, NORMAL, TEXCOORD_0, TANGENT) are missing or out of bounds.");
  }

  const tinygltf::Accessor &positionAccessor = model.accessors[positionAttrIndex];
  const tinygltf::Accessor &normalAccessor = model.accessors[normalAttrIndex];
  const tinygltf::Accessor &uvAccessor = model.accessors[uvAttrIndex];
  const tinygltf::Accessor &tangentAccessor = model.accessors[tangentAttrIndex];

  // Reserve space for vertex data
  std::vector<float> vertexData;
  vertexData.reserve(positionAccessor.count * FLOATS_PER_VERTEX);

  // Retrieve attribute data pointers. Note that bitangents are computed from normals and tangents.
  const float *positions = getFloatAttribute(model, positionAccessor);
  const float *normals = getFloatAttribute(model, normalAccessor);
  const float *uvs = getFloatAttribute(model, uvAccessor);
  const float *tangents = getFloatAttribute(model, tangentAccessor);

  // Populate vertex data
  for (size_t i = 0; i < positionAccessor.count; ++i) {
    // Position
    vertexData.push_back(positions[i * 3 + 0]);
    vertexData.push_back(positions[i * 3 + 1]);
    vertexData.push_back(positions[i * 3 + 2]);

    // UV
    vertexData.push_back(uvs[i * 2 + 0]);
    vertexData.push_back(uvs[i * 2 + 1]);

    // Normal
    glm::vec3 normal(
        normals[i * 3 + 0],
        normals[i * 3 + 1],
        normals[i * 3 + 2]);
    vertexData.push_back(normal.x);
    vertexData.push_back(normal.y);
    vertexData.push_back(normal.z);

    // Calculate tangent and bitangent
    glm::vec3 tangent(
        tangents[i * 4 + 0],
        tangents[i * 4 + 1],
        tangents[i * 4 + 2]);
    float sign = tangents[i * 4 + 3];
    glm::vec3 bitangent = glm::cross(normal, tangent) * sign;

    // Tangent
    vertexData.push_back(tangent.x);
    vertexData.push_back(tangent.y);
    vertexData.push_back(tangent.z);

    // Bitangent
    vertexData.push_back(bitangent.x);
    vertexData.push_back(bitangent.y);
    vertexData.push_back(bitangent.z);
  }

  // Create vertex data vector
  std::vector<VertexAttribute> vertexAttributes = {
      {"POSITION", 3},
      {"TEXCOORD_0", 2},
      {"NORMAL", 3},
      {"TANGENT", 3},
      {"BITANGENT", 3},
  };

  // Create mesh depending on whether indices are present
  utils::Result<Mesh> meshResult;
  if (primitive.indices >= 0) {
    const auto &indexAccessor = model.accessors[primitive.indices];
    const tinygltf::BufferView &indexBufferView = model.bufferViews[indexAccessor.bufferView];
    const tinygltf::Buffer &indexBuffer = model.buffers[indexBufferView.buffer];
    std::vector<unsigned int> indices;
    indices.reserve(indexAccessor.count);
    for (size_t i = 0; i < indexAccessor.count; ++i) {
      size_t byteOffset = indexAccessor.byteOffset + indexBufferView.byteOffset + i * sizeof(uint16_t);
      uint16_t index = *reinterpret_cast<const uint16_t *>(&indexBuffer.data[byteOffset]);
      indices.push_back(static_cast<unsigned int>(index));
    }
    meshResult = MeshFactory::createMeshIndexed(std::move(vertexData), std::move(indices), std::move(vertexAttributes));
  } else {
    meshResult = MeshFactory::createMeshNonIndexed(std::move(vertexData), std::move(vertexAttributes));
  }

  return meshResult;
}

const float *GltfLoader::getFloatAttribute(const tinygltf::Model &model,
                                           const tinygltf::Accessor &accessor) {
  if (accessor.componentType != TINYGLTF_COMPONENT_TYPE_FLOAT) {
    return nullptr;
  }

  const tinygltf::BufferView &bufferView = model.bufferViews[accessor.bufferView];
  const tinygltf::Buffer &buffer = model.buffers[bufferView.buffer];

  size_t byteOffset = accessor.byteOffset + bufferView.byteOffset;
  return reinterpret_cast<const float *>(&buffer.data[byteOffset]);
}
