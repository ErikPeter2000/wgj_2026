#include "proc_world/core/graphics/graphics.h"

#include <glad/glad.h>


using namespace proc_world;
using namespace proc_world::graphics;

Graphics::~Graphics() {
  // Destroy GLFW window and terminate GLFW
  if (windowPtr) {
    glfwTerminate();
    windowPtr.reset();
  }
}

Graphics::Graphics(Graphics &&other) noexcept
    : windowPtr(std::move(other.windowPtr)),
      windowSize(other.windowSize),
      windowTitle(std::move(other.windowTitle)) {}

Graphics &Graphics::operator=(Graphics &&other) noexcept {
  if (this != &other) {
    windowPtr = std::move(other.windowPtr);
    windowSize = other.windowSize;
    windowTitle = std::move(other.windowTitle);
  }
  return *this;
}

utils::Result<void> Graphics::preparePass(uint32_t fbo, float r, float g, float b, float a) {
  glBindFramebuffer(GL_FRAMEBUFFER, fbo);

  // Clear color and depth buffers
  glClearColor(r, g, b, a);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  // Check for OpenGL errors
  GLenum err;
  if ((err = glGetError()) != GL_NO_ERROR) {
    return utils::Result<void>(std::format("OpenGL error during scene preparation: {}", err));
  }
  return utils::Result<void>();
}

utils::Result<void> Graphics::pollEvents() {
  glfwPollEvents();
  return utils::Result<void>();
}

utils::Result<void> Graphics::processInput() {
  if (!windowPtr) {
    return utils::Result<void>("Window pointer is null");
  }

  if (glfwGetKey(windowPtr.get(), GLFW_KEY_ESCAPE) == GLFW_PRESS) {
    glfwSetWindowShouldClose(windowPtr.get(), true);
  }

  return utils::Result<void>();
}

utils::Result<void> Graphics::swapBuffers() {
  if (windowPtr) {
    glfwSwapBuffers(windowPtr.get());
    return utils::Result<void>();
  } else {
    return utils::Result<void>("Window pointer is null");
  }
}
