#include "proc_world/core/graphics/graphics.h"

#include "proc_world/core/graphics/input_mappings.h"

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
      windowTitle(std::move(other.windowTitle)),
      lastMousePos(other.lastMousePos) {}

Graphics &Graphics::operator=(Graphics &&other) noexcept {
  if (this != &other) {
    windowPtr = std::move(other.windowPtr);
    windowSize = other.windowSize;
    windowTitle = std::move(other.windowTitle);
    lastMousePos = other.lastMousePos;
  }
  return *this;
}

utils::Result<void> Graphics::preparePass(uint32_t fbo, Color clearColor) {
  // Bind the specified framebuffer
  glBindFramebuffer(GL_FRAMEBUFFER, fbo);

  // Clear color and depth buffers
  glClearColor(clearColor.r, clearColor.g, clearColor.b, clearColor.a);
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

utils::Result<void> Graphics::processInput(input::InputResponse &response) {
  // Check if window pointer is valid
  if (!windowPtr) {
    return utils::Result<void>("Window pointer is null");
  }

  // Clear previous input states
  response.pressed.clear();
  response.released.clear();
  response.mouseDeltaX = 0.0f;
  response.mouseDeltaY = 0.0f;

  // Close window on ESC key press
  if (glfwGetKey(windowPtr.get(), GLFW_KEY_ESCAPE) == GLFW_PRESS) {
    glfwSetWindowShouldClose(windowPtr.get(), true);
  }

  // Process keyboard input
  for (size_t k = static_cast<size_t>(input::KEY_FIRST); k <= static_cast<size_t>(input::KEY_LAST); ++k) {
    input::KEY key = static_cast<input::KEY>(k);
    int state = glfwGetKey(windowPtr.get(), keyToGlfw(key));
    if (state == GLFW_PRESS) {
      response.pressed.push_back(key);
    } else if (state == GLFW_RELEASE) {
      response.released.push_back(key);
    }
  }

  // Process mouse button input
  for (size_t b = static_cast<size_t>(input::MOUSE_BUTTON_FIRST); b <= static_cast<size_t>(input::MOUSE_BUTTON_LAST); ++b) {
    input::MOUSE_BUTTON button = static_cast<input::MOUSE_BUTTON>(b);
    int state = glfwGetMouseButton(windowPtr.get(), mouseButtonToGlfw(button));
    if (state == GLFW_PRESS) {
      response.pressed.push_back(button);
    } else if (state == GLFW_RELEASE) {
      response.released.push_back(button);
    }
  }

  // Process mouse movement
  glm::dvec2 currentMousePos;
  glfwGetCursorPos(windowPtr.get(), &currentMousePos.x, &currentMousePos.y);
  glm::dvec2 mouseDelta = currentMousePos - lastMousePos;
  response.mouseDeltaX = static_cast<float>(mouseDelta.x);
  response.mouseDeltaY = static_cast<float>(mouseDelta.y);
  lastMousePos = currentMousePos;

  return utils::Result<void>();
}

utils::Result<void> Graphics::swapBuffers() {
  // Swap bufers if window pointer is valid
  if (windowPtr) {
    glfwSwapBuffers(windowPtr.get());
    return utils::Result<void>();
  } else {
    return utils::Result<void>("Window pointer is null");
  }
}

utils::Result<void> Graphics::registerFramebufferSizeCallback(GLFWframebuffersizefun callback) {
  // Register callback if window pointer is valid
  if (windowPtr) {
    glfwSetFramebufferSizeCallback(windowPtr.get(), callback);
    return utils::Result<void>();
  } else {
    return utils::Result<void>("Window pointer is null");
  }
}

utils::Result<void> Graphics::setUserPointer(void *pointer) {
  // Set user pointer if window pointer is valid
  if (windowPtr) {
    glfwSetWindowUserPointer(windowPtr.get(), pointer);
    return utils::Result<void>();
  } else {
    return utils::Result<void>("Window pointer is null");
  }
}

utils::Result<void> Graphics::setSize(int width, int height) {
  // Set window size if window pointer is valid
  if (windowPtr) {
    glfwSetWindowSize(windowPtr.get(), width, height);
    windowSize = {width, height};
    glViewport(0, 0, width, height);
    return utils::Result<void>();
  } else {
    return utils::Result<void>("Window pointer is null");
  }
}
