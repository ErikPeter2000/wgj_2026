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
  /// @brief Default constructor for components.
  explicit Component() = default;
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
  MeshRenderer(utils::Handle<graphics::Mesh> meshHandle = {},
               utils::Handle<graphics::Material> materialHandle = {})
      : mesh(meshHandle), material(materialHandle) {}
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
  Camera(float fov,
         float aspectRatio,
         float nearPlane,
         float farPlane)
      : fov(fov), aspectRatio(aspectRatio), nearPlane(nearPlane), farPlane(farPlane) {}

  /// @brief Computes the projection matrix for the camera.
  /// @return The projection matrix as a glm::mat4.
  inline glm::mat4 getProjectionMatrix() const {
    return glm::perspective(glm::radians(fov), aspectRatio, nearPlane, farPlane);
  }

  /// @brief Computes the view matrix for the camera based on the provided transform.
  /// @param transform The transform of the camera GameObject.
  /// @return The view matrix as a glm::mat4.
  inline glm::mat4 getViewMatrix(const Transform &transform) const {
    glm::mat4 view = glm::mat4_cast(glm::conjugate(transform.rotation));
    view = glm::translate(view, -transform.position);
    return view;
  }
};

/// @class Light
/// @brief Component representing a light source in the scene.
class Light : public Component {
public:
  glm::vec3 color; ///< Color of the light.
  float intensity; ///< Intensity of the light.

  /// @brief Constructs a Light with specified color and intensity.
  /// @param color Color of the light.
  /// @param intensity Intensity of the light.
  Light(const glm::vec3 &color, float intensity) : color(color), intensity(intensity) {}
};

} // namespace proc_world::game_objects
