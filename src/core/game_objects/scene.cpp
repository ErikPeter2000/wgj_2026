#include "wgj_2026/core/game_objects/scene.h"

#include "wgj_2026/core/game_objects/camera.h"
#include "wgj_2026/core/game_objects/component.h"
#include "wgj_2026/core/game_objects/game_object.h"
#include "wgj_2026/core/game_objects/light.h"

using namespace wgj_2026;
using namespace wgj_2026::game_objects;

utils::Result<GameObject *> Scene::getGameObject(size_t index) {
  if (index >= gameObjects.size()) {
    return utils::Result<GameObject *>(std::format("GameObject index {} out of bounds (size: {})", index, gameObjects.size()));
  }
  return utils::Result<GameObject *>(gameObjects[index].get());
}

utils::Result<const GameObject *> Scene::getGameObjectConst(size_t index) const {
  if (index >= gameObjects.size()) {
    return utils::Result<const GameObject *>(std::format("GameObject index {} out of bounds (size: {})", index, gameObjects.size()));
  }
  return utils::Result<const GameObject *>(gameObjects[index].get());
}

GameObject *Scene::getGameObjectByName(std::string_view name) {
  // Return the first GameObject with the given name
  for (auto &gameObject : gameObjects) {
    if (gameObject->name == name) {
      return gameObject.get();
    }
  }
  return nullptr;
}

const GameObject *Scene::getGameObjectByNameConst(std::string_view name) const {
  for (auto &gameObject : gameObjects) {
    if (gameObject->name == name) {
      return gameObject.get();
    }
  }
  return nullptr;
}

utils::Result<size_t> Scene::addGameObject(GameObject &&gameObject) {
  return prepareNewGameObjectForScene(std::move(gameObject));
}

utils::Result<void> Scene::setActiveCamera(size_t cameraIndex) {
  if (cameraIndex >= gameObjects.size()) {
    return utils::Result<void>(std::format("Camera index {} out of bounds (size: {})", cameraIndex, gameObjects.size()));
  }

  auto cameraComponent = gameObjects[cameraIndex]->getComponent<Camera>();
  if (!cameraComponent) {
    return utils::Result<void>(std::format("GameObject at index {} does not have a Camera component", cameraIndex));
  }

  activeCameraIndex = cameraIndex;
  return utils::Result<void>();
}

utils::Result<GameObject *> Scene::getActiveCamera() {
  if (!activeCameraIndex.has_value()) {
    return utils::Result<GameObject *>("No active camera set in the scene");
  }

  return getGameObject(activeCameraIndex.value());
}

utils::Result<size_t> Scene::prepareNewGameObjectForScene(GameObject &&gameObject) {
  size_t index = gameObjects.size();

  // Register this as the active camera if this is the first camera to be added to the scene
  if (gameObject.getComponent<Camera>()) {
    cameras.push_back(index);
    if (!activeCameraIndex.has_value()) {
      activeCameraIndex = index;
    }
  }

  // Register the light if this GameObject has a light component
  if (gameObject.getComponent<Light>()) {
    lights.push_back(index);
  }

  // Add the GameObject to the scene
  gameObjects.push_back(std::make_unique<GameObject>(std::move(gameObject)));

  // Lock the GameObject's components
  gameObjects[index]->syncComponents();

  return utils::Result<size_t>(index);
}
