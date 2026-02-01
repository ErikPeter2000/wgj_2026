#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include "proc_world/core/game_objects/game_object.h"
#include "proc_world/core/graphics/material.h"
#include "proc_world/core/graphics/mesh.h"
#include "proc_world/core/utils/handle.h"

namespace proc_world::game_objects {

/// @class Component
/// @brief Base class for all components that can be attached to a GameObject.
class Component {
public:
  virtual ~Component() = default;

protected:
  /// @brief Constructs a Component associated with a specific GameObject.
  /// @param owner Reference to the owning GameObject.
  explicit Component(GameObject &owner) : owner(owner) {}

  GameObject &owner; ///< Reference to the owning GameObject.
};

/// @class MeshRenderer
/// @brief Component responsible for rendering a mesh with a material.
class MeshRenderer : public Component {
public:
  utils::Handle<graphics::Mesh> mesh;         ///< Handle to the mesh to be rendered.
  utils::Handle<graphics::Material> material; ///< Handle to the material used for rendering.

  /// @brief Constructs a MeshRenderer with optional mesh and material handles.
  /// @param meshHandle Handle to the mesh (default is an invalid handle).
  /// @param materialHandle Handle to the material (default is an invalid handle).
  MeshRenderer(GameObject &owner,
               utils::Handle<graphics::Mesh> meshHandle = {},
               utils::Handle<graphics::Material> materialHandle = {})
      : Component(owner), mesh(meshHandle), material(materialHandle) {}
};

/// @class Camera
/// @brief Component representing a camera in the scene.
class Camera : public Component {
public:
  float fov;         ///< Field of view in degrees.
  float aspectRatio; ///< Aspect ratio of the camera.
  float nearPlane;   ///< Near clipping plane distance.
  float farPlane;    ///< Far clipping plane distance.

  /// @brief Constructs a Camera with specified parameters.
  /// @param fov Field of view in degrees.
  /// @param aspectRatio Aspect ratio of the camera.
  /// @param nearPlane Near clipping plane distance.
  /// @param farPlane Far clipping plane distance.
  Camera(GameObject &owner,
         float fov,
         float aspectRatio,
         float nearPlane,
         float farPlane)
      : Component(owner), fov(fov), aspectRatio(aspectRatio), nearPlane(nearPlane), farPlane(farPlane) {}

  /// @brief Computes the projection matrix for the camera.
  /// @return The projection matrix as a glm::mat4.
  inline glm::mat4 getProjectionMatrix() const {
    return glm::perspective(glm::radians(fov), aspectRatio, nearPlane, farPlane);
  }

  /// @brief Computes the view matrix for the camera based on its transform.
  /// @param transform The transform of the camera.
  /// @return The view matrix as a glm::mat4.
  inline glm::mat4 getViewMatrix() const {
    glm::mat4 view = glm::mat4(1.0f);
    view = glm::translate(view, -owner.transform.position);
    view = view * glm::mat4_cast(glm::conjugate(owner.transform.rotation));
    return view;
  }
};

} // namespace proc_world::game_objects
