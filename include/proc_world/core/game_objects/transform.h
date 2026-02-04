#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <vector>

namespace proc_world::game_objects {

/// @class Transform
/// @brief Represents the position, rotation, and scale of a game object.
class Transform {
public:
  glm::vec3 position{0.0f, 0.0f, 0.0f};       ///< Position of the object in 3D space.
  glm::quat rotation{1.0f, 0.0f, 0.0f, 0.0f}; ///< Rotation of the object as a quaternion.
  glm::vec3 scale{1.0f, 1.0f, 1.0f};          ///< Scale of the object along each axis.

  /// @brief Computes the model matrix based on position, rotation, and scale.
  /// @return Model matrix as a glm::mat4.
  inline glm::mat4 getModelMatrix() const {
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, position);
    model = model * glm::mat4_cast(rotation);
    model = glm::scale(model, scale);
    return model;
  }

  /// @brief Computes the forward direction vector based on the rotation.
  /// @return Forward direction (-Z) vector as a glm::vec3.
  inline glm::vec3 forward() const {
    return rotation * glm::vec3(0.0f, 0.0f, -1.0f);
  }

  /// @brief Computes the right direction vector based on the rotation.
  /// @return Right direction (+X) vector as a glm::vec3.
  inline glm::vec3 right() const {
    return rotation * glm::vec3(1.0f, 0.0f, 0.0f);
  }

  /// @brief Computes the up direction vector based on the rotation.
  /// @return Up direction (+Y) vector as a glm::vec3.
  inline glm::vec3 up() const {
    return rotation * glm::vec3(0.0f, 1.0f, 0.0f);
  }

  // @brief Creates a Transform from a 4x4 column-major matrix.
  //
  // This is useful when loading from glTF formats.
  //
  // @param matrixData Vector of 16 doubles representing the matrix.
  // @return Transform instance.
  static Transform fromMatrix(const std::vector<double> &matrixData);
};

}; // namespace proc_world::game_objects
