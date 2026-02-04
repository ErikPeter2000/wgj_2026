#include "proc_world/core/game_objects/transform.h"

using namespace proc_world;
using namespace proc_world::game_objects;

Transform Transform::fromMatrix(const std::vector<double> &matrixData) {
  Transform transform;

  if (matrixData.size() != 16) {
    return transform; // Return default transform if matrix data is invalid
  }

  glm::mat4 matrix(1.0f);
  for (size_t i = 0; i < 16; ++i) {
    matrix[i % 4][i / 4] = static_cast<float>(matrixData[i]);
  }

  // Extract translation
  transform.position = glm::vec3(matrix[3][0], matrix[3][1], matrix[3][2]);

  // Extract scale
  glm::vec3 scale;
  scale.x = glm::length(glm::vec3(matrix[0][0], matrix[0][1], matrix[0][2]));
  scale.y = glm::length(glm::vec3(matrix[1][0], matrix[1][1], matrix[1][2]));
  scale.z = glm::length(glm::vec3(matrix[2][0], matrix[2][1], matrix[2][2]));
  transform.scale = scale;

  // Remove scale from rotation matrix
  glm::mat4 rotationMatrix = matrix;
  rotationMatrix[0] /= scale.x;
  rotationMatrix[1] /= scale.y;
  rotationMatrix[2] /= scale.z;

  // Extract rotation
  transform.rotation = glm::quat_cast(rotationMatrix);

  return transform;
}
