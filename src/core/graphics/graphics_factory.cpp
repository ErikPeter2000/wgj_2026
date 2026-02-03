#include "proc_world/core/graphics/graphics_factory.h"

#include <glad/glad.h>

#define LOCK_CURSOR

using namespace proc_world;
using namespace proc_world::graphics;

utils::Result<Graphics> GraphicsFactory::createGraphics(uint32_t width, uint32_t height, std::string_view title) {
  // Initialize GLFW
  if (!glfwInit()) {
    return utils::Result<Graphics>("Failed to initialize GLFW");
  }

  // Set GLFW window hints for OpenGL context
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_DEPTH_BITS, 24);

  // Create GLFW window
  GLFWwindow *window = glfwCreateWindow(static_cast<int>(width),
                                        static_cast<int>(height),
                                        title.data(),
                                        nullptr,
                                        nullptr);

  // Check if window creation was successful
  if (!window) {
    glfwTerminate();
    return utils::Result<Graphics>("Failed to create GLFW window");
  }

  // Create Graphics instance
  Graphics graphics;

  // Make the OpenGL context current
  graphics.windowPtr.reset(window);
  glfwMakeContextCurrent(graphics.windowPtr.get());

  // Set initial window size and title
  graphics.windowSize = {width, height};
  graphics.windowTitle = title;

#ifdef LOCK_CURSOR
  // Lock cursor to the window
  glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
#else
  // Center the mouse cursor in the middle of the window
  graphics.lastMousePos = glm::dvec2(width / 2.0, height / 2.0);
#endif

  // Initialize GLAD
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    return utils::Result<Graphics>("Failed to initialize GLAD");
  }

  // Enable depth testing
  glEnable(GL_DEPTH_TEST);

  // Set viewport
  glViewport(0, 0, width, height);

  return utils::Result<Graphics>(std::move(graphics));
}
