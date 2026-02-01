#include <glad/glad.h>

#include "proc_world/core/graphics.h"

using namespace proc_world;
using namespace proc_world::graphics;

Graphics::~Graphics() {
  // Destroy GLFW window and terminate GLFW
  if (windowPtr) {
    glfwTerminate();
    windowPtr.reset();
  }
}

utils::Result<void> Graphics::init(int width, int height, std::string_view title) {
  // Initialize GLFW
  if (!glfwInit()) {
    return utils::Result<void>("Failed to initialize GLFW");
  }

  // Set GLFW window hints for OpenGL context
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_DEPTH_BITS, 24);

  // Create GLFW window
  GLFWwindow *window = glfwCreateWindow(width, height, title.data(), nullptr, nullptr);
  if (!window) {
    glfwTerminate();
    return utils::Result<void>("Failed to create GLFW window");
  }

  // Make the OpenGL context current
  windowPtr.reset(window);
  glfwMakeContextCurrent(windowPtr.get());

  windowSize = {width, height};
  windowTitle = title;

  // Initialize GLAD
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    return utils::Result<void>("Failed to initialize GLAD");
  }

  // Enable depth testing
  glEnable(GL_DEPTH_TEST);

  // Create and bind an FBO
  glGenFramebuffers(1, &screenFbo);
  glBindFramebuffer(GL_FRAMEBUFFER, screenFbo);

  // Initialize and attach the screem texture
  initScreenTexture(width, height);
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, screenTexture, 0);

  // Initialize and attach the depth texture
  initDepthTexture(width, height);
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, screenDepthTexture, 0);

  // Check if the FBO is complete
  if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
    return utils::Result<void>("Failed to create framebuffer object");
  }

  // Unbind the FBO
  glBindFramebuffer(GL_FRAMEBUFFER, 0);

  // Initialize the screen quad
  initScreenQuad();

  return utils::Result<void>();
}

utils::Result<void> Graphics::prepareScenePass() {
  glBindFramebuffer(GL_FRAMEBUFFER, screenFbo);
  glViewport(0, 0, windowSize.first, windowSize.second);
  glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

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
  // Bind default framebuffer
  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  glViewport(0, 0, windowSize.first, windowSize.second);
  glClear(GL_COLOR_BUFFER_BIT);

  // Bind screen texture and draw quad to display FBO contents
  glBindVertexArray(screenQuadVao);
  glBindTexture(GL_TEXTURE_2D, screenTexture);
  glDrawArrays(GL_TRIANGLES, 0, 6);
  glBindVertexArray(0);

  if (windowPtr) {
    glfwSwapBuffers(windowPtr.get());
    return utils::Result<void>();
  } else {
    return utils::Result<void>("Window pointer is null");
  }
}

void Graphics::initScreenTexture(unsigned int width, unsigned int height) {
  glGenTextures(1, &screenTexture);
  glBindTexture(GL_TEXTURE_2D, screenTexture);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glBindTexture(GL_TEXTURE_2D, 0);
}

void Graphics::initDepthTexture(unsigned int width, unsigned int height) {
  glGenTextures(1, &screenDepthTexture);
  glBindTexture(GL_TEXTURE_2D, screenDepthTexture);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, width, height, 0, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, NULL);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glBindTexture(GL_TEXTURE_2D, 0);
}

void Graphics::initScreenQuad() {
  float quadVertices[] = {
      // positions   // texCoords
      -1.0f, 1.0f, 0.0f, 1.0f,
      -1.0f, -1.0f, 0.0f, 0.0f,
      1.0f, -1.0f, 1.0f, 0.0f,

      -1.0f, 1.0f, 0.0f, 1.0f,
      1.0f, -1.0f, 1.0f, 0.0f,
      1.0f, 1.0f, 1.0f, 1.0f};

  glGenVertexArrays(1, &screenQuadVao);
  glGenBuffers(1, &screenQuadVbo);
  glBindVertexArray(screenQuadVao);
  glBindBuffer(GL_ARRAY_BUFFER, screenQuadVbo);
  glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), &quadVertices, GL_STATIC_DRAW);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)(2 * sizeof(float)));
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindVertexArray(0);
}
