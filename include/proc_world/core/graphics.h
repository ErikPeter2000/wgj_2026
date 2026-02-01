#pragma once

#ifndef GLAD_GL_H
#include <glad/glad.h>

#include <GLFW/glfw3.h>
#endif

#include <memory>
#include <utility>

#include "proc_world/core/shader.h"
#include "proc_world/core/utils/handle.h"
#include "proc_world/core/utils/result.h"

namespace proc_world::graphics {

/// @class Graphics
/// @brief Manages the graphics rendering context and window.
class Graphics {
public:
  /// @brief Constructor.
  Graphics() : windowPtr(nullptr, glfwDestroyWindow), windowSize({0, 0}), windowTitle("") {};

  /// @brief Destructor.
  ~Graphics();

  /// @brief Creates a window and initializes the rendering context.
  /// @param width Width of the window.
  /// @param height Height of the window.
  /// @param title Title of the window.
  /// @return Result indicating success or failure of the window creation.
  utils::Result<void> init(int width, int height, std::string_view title);

  /// @brief Prepares state for the scene rendering pass.
  utils::Result<void> prepareScenePass();

  /// @brief Polls for and processes GLFW window events.
  /// @return Result indicating success or failure of the event polling operation.
  utils::Result<void> pollEvents();

  /// @brief Swaps the front and back render buffers.
  /// @return Result indicating success or failure of the buffer swap operation.
  utils::Result<void> swapBuffers();

  /// @brief Processes input events.
  /// @return Result indicating success or failure of the input processing operation.
  utils::Result<void> processInput();

  /// @brief Gets the window title.
  /// @return The window title as a string view.
  inline std::string_view getTitle() const noexcept { return windowTitle; }

  /// @brief Gets window dimensions.
  /// @return A pair containing the window width and height.
  inline std::pair<int, int> getSize() const noexcept { return windowSize; }

  /// @brief Checks if the window is requested to close.
  /// @return True if the window should close, false otherwise.
  inline bool shouldClose() const {
    return windowPtr ? glfwWindowShouldClose(windowPtr.get()) : true;
  }

  /// @brief Enables post-processing with the specified shader.
  /// @param postProcessShader Shader to use for post-processing.
  void enablePostProcessing(utils::Handle<graphics::Shader> postProcessShader);

  /// @brief Disables post-processing.
  void disablePostProcessing();

private:
  std::unique_ptr<GLFWwindow, decltype(&glfwDestroyWindow)> windowPtr; ///< Pointer to the GLFW window.
  std::pair<int, int> windowSize;                                      ///< Current window width and height.
  std::string windowTitle;                                             ///< Window title.
  unsigned int screenQuadVao;                                          ///< VAO for screen quad.
  unsigned int screenQuadVbo;                                          ///< VBO for screen quad.
  unsigned int screenFbo;                                              ///< FBO for post-processing.
  unsigned int screenTexture;                                          ///< Color buffer texture.
  unsigned int screenDepthTexture;                                     ///< Depth buffer texture.
  bool postProcessingEnabled = false;                                  ///< Flag to enable/disable post-processing.
  utils::Handle<graphics::Shader> postProcessShader;                   ///< Shader for post-processing.

  /// @brief Initializes the screen texture.
  void initScreenTexture(unsigned int width, unsigned int height);

  /// @brief Initializes the depth texture.
  void initDepthTexture(unsigned int width, unsigned int height);

  /// @brief Initializes the screen quad.
  void initScreenQuad();
};

} // namespace proc_world::graphics
