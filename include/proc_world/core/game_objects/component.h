#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <vector>

#include "proc_world/core/graphics/material.h"
#include "proc_world/core/graphics/mesh.h"
#include "proc_world/core/physics/physics_world.h"
#include "proc_world/core/utils/handle.h"
#include "proc_world/core/utils/result.h"

namespace proc_world::game_objects {

class GameObject; // Forward declaration of GameObject to avoid circular dependency.

/// @class Component
/// @brief Base class for all components that can be attached to a GameObject.
///
/// Components define specific behaviors or properties of GameObjects.
///
class Component {
public:
  /// @brief Virtual destructor.
  virtual ~Component() = default;

  inline void setOwner(GameObject *newOwner) { owner = newOwner; }

protected:
  /// @brief Constructor.
  explicit Component(GameObject *owner) : owner(owner) {}

  GameObject *owner = nullptr; ///< Pointer to the owning GameObject.
};

/// @class MeshRenderer
/// @brief Component for rendering a mesh with a material.
class MeshRenderer : public Component {
public:
  std::vector<utils::Handle<graphics::Mesh>> meshes; ///< Handle to the meshes to be rendered.
  utils::Handle<graphics::Material> material;        ///< Handle to the material used for rendering.

  /// @brief Constructs a MeshRenderer with no meshes nor material.
  MeshRenderer(GameObject *owner) : Component(owner) {}

  /// @brief Constructs a MeshRenderer with given meshes and material.
  /// @param meshes Vector of mesh handles.
  /// @param materialHandle Material handle.
  MeshRenderer(GameObject *owner,
               std::vector<utils::Handle<graphics::Mesh>> &&mesheHandles,
               utils::Handle<graphics::Material> materialHandle)
      : Component(owner), meshes(std::move(mesheHandles)), material(materialHandle) {}

  /// @brief Constructs a MeshRenderer with a single mesh and material.
  /// @param meshHandle Mesh handle.
  /// @param materialHandle Material handle.
  MeshRenderer(GameObject *owner,
               utils::Handle<graphics::Mesh> meshHandle,
               utils::Handle<graphics::Material> materialHandle)
      : Component(owner), meshes({meshHandle}), material(materialHandle) {}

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

// @class RigidBody
// @brief Component representing a rigid body for physics simulation.
class RigidBody : public Component {
public:
  utils::Handle<physics::PhysicsObject> internalObject; ///< Handle to the physics object representing the rigid body.

  /// @brief Constructs a RigidBody with the given Bullet rigid body handle.
  /// @param bodyHandle Handle to the Bullet rigid body.
  RigidBody(GameObject *owner, const utils::Handle<physics::PhysicsObject> &physicsObjectHandle)
      : Component(owner), internalObject(physicsObjectHandle) {}

  /// @brief Updates the GameObject's transform based on the physics simulation.
  /// @param physicsWorld The physics world containing the rigid body.
  /// @return Result indicating success or failure of the update operation.
  utils::Result<void> updateFromPhysics(physics::PhysicsWorld &physicsWorld);
};

// class GenericComponent : public Component {
// public:
//   using ComponentCallback = std::function<void(graphics::RenderSystem &)>;
//
//   ComponentCallback callback; ///< Callback function for custom rendering logic.
//
//   /// @brief Constructs a GenericComponent with the given render callback.
//   /// @param renderCallback Callback function for custom rendering logic.
//   GenericComponent(GameObject *owner, ComponentCallback renderCallback)
//       : Component(owner), callback(std::move(renderCallback)) {}
//
//   /// @brief Executes the callback for this component.
//   /// @param renderSystem The render system to pass to the callback.
//   void execute(graphics::RenderSystem &renderSystem) {
//     if (callback) {
//       callback(renderSystem);
//     }
//   }
// };

} // namespace proc_world::game_objects
