#pragma once

#include <glm/glm.hpp>

#include "proc_world/core/game_objects/component.h"

namespace proc_world::game_objects {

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
  Light(GameObject *owner,
        Type type,
        const glm::vec3 &color,
        float intensity,
        float range = 10.0f,
        float innerAngle = 0.0f,
        float outerAngle = 45.0f)
      : Component(owner), type(type), color(color), intensity(intensity), range(range),
        innerAngle(innerAngle), outerAngle(outerAngle) {}
};

} // namespace proc_world::game_objects
