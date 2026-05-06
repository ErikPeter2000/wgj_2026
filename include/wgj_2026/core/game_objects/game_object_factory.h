#pragma once

#include <glm/glm.hpp>
#include <string_view>

#include "proc_world/core/game_objects/game_object.h"
#include "proc_world/core/graphics/material.h"
#include "proc_world/core/graphics/mesh.h"
#include "proc_world/core/utils/handle.h"
#include "proc_world/core/utils/result.h"

namespace proc_world::game_objects {

/// @class GameObjectFactory
/// @brief Factory class for creating GameObject instances with various components.
class GameObjectFactory {
public:
  /// @brief Creates an empty GameObject instance at the specified position.
  /// @param name The name of the new GameObject.
  /// @param position The position of the new GameObject.
  /// @return Result containing the new GameObject instance.
  static utils::Result<GameObject> createEmptyGameObject(std::string_view name, glm::vec3 position);

  /// @brief Creates a GameObject with a MeshRenderer component.
  /// @param name The name of the new GameObject.
  /// @param position The position of the new GameObject.
  /// @param meshHandle Handle to the mesh to be rendered.
  /// @param materialHandle Handle to the material used for rendering.
  /// @return Result containing the new GameObject instance with a MeshRenderer component.
  static utils::Result<GameObject> createMeshGameObject(std::string_view name,
                                                        glm::vec3 position,
                                                        utils::Handle<graphics::Mesh> meshHandle,
                                                        utils::Handle<graphics::Material> materialHandle);

  /// @brief Creates a GameObject with a Camera component.
  /// @param position The position of the new GameObject.
  /// @param fov Field of view in degrees.
  /// @param aspectRatio Aspect ratio of the camera.
  /// @param nearPlane Near clipping plane distance.
  /// @param farPlane Far clipping plane distance.
  /// @return Result containing the new GameObject instance with a Camera component.
  static utils::Result<GameObject> createCameraGameObject(std::string_view name,
                                                          glm::vec3 position,
                                                          glm::vec3 forward,
                                                          float fov,
                                                          float aspectRatio,
                                                          float nearPlane,
                                                          float farPlane);

  /// @brief Creates a GameObject with a Light component.
  /// @param position The position of the new GameObject.
  /// @param color Color of the light.
  /// @param intensity Intensity of the light.
  /// @return Result containing the new GameObject instance with a Light component.
  static utils::Result<GameObject> createLightGameObject(std::string_view name,
                                                         glm::vec3 position,
                                                         glm::vec3 color,
                                                         float intensity);
};

} // namespace proc_world::game_objects
