#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include "proc_world/core/game_objects/transform.h"
#include "proc_world/core/graphics/material.h"
#include "proc_world/core/graphics/mesh.h"
#include "proc_world/core/utils/handle.h"

namespace proc_world::game_objects {

/// @class Component
/// @brief Base class for all components that can be attached to a GameObject.
///
/// Components define specific behaviors or properties of GameObjects.
///
class Component {
public:
  /// @brief Virtual destructor.
  virtual ~Component() = default;

protected:
  /// @brief Constructor.
  explicit Component() = default;
};

/// @class MeshRenderer
/// @brief Component for rendering a mesh with a material.
class MeshRenderer : public Component {
public:
  std::vector<utils::Handle<graphics::Mesh>> meshes; ///< Handle to the meshes to be rendered.
  utils::Handle<graphics::Material> material;        ///< Handle to the material used for rendering.

  /// @brief Default constructor.
  MeshRenderer() = default;

  /// @brief Constructs a MeshRenderer with given meshes and material.
  /// @param meshes Vector of mesh handles.
  /// @param materialHandle Material handle.
  MeshRenderer(std::vector<utils::Handle<graphics::Mesh>> &&meshes,
               utils::Handle<graphics::Material> materialHandle)
      : meshes(std::move(meshes)), material(materialHandle) {}

  /// @brief Constructs a MeshRenderer with a single mesh and material.
  /// @param meshHandle Mesh handle.
  /// @param materialHandle Material handle.
  MeshRenderer(utils::Handle<graphics::Mesh> meshHandle,
               utils::Handle<graphics::Material> materialHandle)
      : meshes({meshHandle}), material(materialHandle) {}

  /// @brief Adds a mesh handle to the renderer.
  /// @param meshHandle Mesh handle to add.
  inline void addMesh(const utils::Handle<graphics::Mesh> &meshHandle) { meshes.push_back(meshHandle); }
};

/// @class Camera
/// @brief Component representing a camera in the scene.
class Camera : public Component {
public:
  float fov;         ///< Field of view in degrees.
  float aspectRatio; ///< Aspect ratio of the camera.
  float nearPlane;   ///< Near clipping plane distance.
  float farPlane;    ///< Far clipping plane distance.

  /// @brief Constructor with specified parameters.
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
  /// @return Projection matrix as a glm::mat4.
  inline glm::mat4 getProjectionMatrix() const {
    return glm::perspective(glm::radians(fov), aspectRatio, nearPlane, farPlane);
  }

  /// @brief Computes the view matrix for the camera based on the provided transform.
  /// @param transform The transform of the camera GameObject.
  /// @return View matrix as a glm::mat4.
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
  enum class Type { Point,
                    Spot };

  Type type;        ///< Type of the light (Point or Spot).
  glm::vec3 color;  ///< Color of the light.
  float intensity;  ///< Intensity of the light.
  float range;      ///< Maximum range of the light.
  float innerAngle; ///< Inner cone angle for spotlights (in degrees).
  float outerAngle; ///< Outer cone angle for spotlights (in degrees).

  /// @brief Constructs a Light with specified parameters.
  Light(Type type, const glm::vec3 &color, float intensity, float range = 10.0f, float innerAngle = 0.0f, float outerAngle = 45.0f)
      : type(type), color(color), intensity(intensity), range(range), innerAngle(innerAngle), outerAngle(outerAngle) {}
};

} // namespace proc_world::game_objects
