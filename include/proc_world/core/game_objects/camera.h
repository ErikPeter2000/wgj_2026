#pragma once

#include "proc_world/core/game_objects/component.h"
#include "proc_world/core/utils/result.h"

namespace proc_world::game_objects {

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
  Camera(GameObject *owner,
         float fov,
         float aspectRatio,
         float nearPlane,
         float farPlane)
      : Component(owner), fov(fov), aspectRatio(aspectRatio), nearPlane(nearPlane), farPlane(farPlane) {}

  /// @brief Computes the projection matrix for the camera.
  /// @return Projection matrix as a glm::mat4.
  inline glm::mat4 getProjectionMatrix() const {
    return glm::perspective(glm::radians(fov), aspectRatio, nearPlane, farPlane);
  }

  /// @brief Computes the view matrix for the camera based on the provided transform.
  /// @return View matrix as a glm::mat4.
  utils::Result<glm::mat4> getViewMatrix() const;
};

} // namespace proc_world::game_objects
