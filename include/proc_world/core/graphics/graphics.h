#pragma once

#include "proc_world/core/graphics/color.h"
#include "proc_world/core/input/input_handler.h"
#ifndef GLAD_GL_H
#include <glad/glad.h>

#include <GLFW/glfw3.h>
#endif

#include <glm/glm.hpp>
#include <memory>
#include <utility>

#include "proc_world/core/utils/result.h"

namespace proc_world::graphics {

/// @class Graphics
/// @brief Manages the GLFW context and window.
class Graphics {
public:
  friend class GraphicsFactory;

  /// @brief Constructor.
  Graphics() : windowPtr(nullptr, glfwDestroyWindow), windowSize({0, 0}),
               windowTitle(""), lastMousePos(0) {};

  /// @brief Destructor.
  ~Graphics();

  /// @brief Move constructor.
  Graphics(Graphics &&other) noexcept;

  /// @brief Move assignment operator.
  Graphics &operator=(Graphics &&other) noexcept;

  /// @brief Prepares state for the rendering pass on the specified framebuffer.
  /// @param fbo Framebuffer object ID to bind.
  /// @param r Red component of the clear color.
  /// @param g Green component of the clear color.
  /// @param b Blue component of the clear color.
  /// @param a Alpha component of the clear color.
  /// @return Result indicating success or failure of the preparation operation.
  utils::Result<void> preparePass(uint32_t fbo, Color clearColor);

  /// @brief Polls for and processes GLFW window events.
  /// @return Result indicating success or failure of the event polling operation.
  utils::Result<void> pollEvents();

  /// @brief Swaps the front and back render buffers.
  /// @return Result indicating success or failure of the buffer swap operation.
  utils::Result<void> swapBuffers();

  /// @brief Processes input events.
  /// @return Result indicating success or failure of the input processing operation.
  utils::Result<void> processInput(input::InputResponse &response);

  /// @brief Registers a GLFW framebuffer size callback for this window.
  /// @param callback The callback function to register.
  /// @return Result indicating success or failure of the registration.
  utils::Result<void> registerFramebufferSizeCallback(GLFWframebuffersizefun callback);

  /// @brief Sets the user pointer for the GLFW window.
  ///
  /// The user pointer can be used to associate custom data with the window, such as a class
  /// instance for callback handling.
  /// @param pointer The pointer to set.
  /// @return Result indicating success or failure of the operation.
  utils::Result<void> setUserPointer(void *pointer);

  /// @brief Sets the window size.
  /// @param width New width.
  /// @param height New height.
  utils::Result<void> setSize(int width, int height);

  /// @brief Gets the window title.
  /// @return The window title as a string view.
  inline std::string_view getTitle() const noexcept { return windowTitle; }

  /// @brief Checks if the window is requested to close.
  /// @return True if the window should close, false otherwise.
  inline bool shouldClose() const {
    return windowPtr ? glfwWindowShouldClose(windowPtr.get()) : true;
  }

  /// @brief Gets window dimensions.
  /// @return A pair containing the window width and height.
  inline std::pair<int, int> getSize() const noexcept { return windowSize; }

  /// @brief Gets the screen width.
  /// @return The width of the window.
  inline int getWidth() const noexcept { return windowSize.first; }

  /// @brief Gets the screen height.
  /// @return The height of the window.
  inline int getHeight() const noexcept { return windowSize.second; }

  /// @brief Gets the current time in seconds since GLFW was initialized.
  /// @return The current time in seconds.
  inline float getTime() const noexcept { return static_cast<float>(glfwGetTime()); }

  Graphics(const Graphics &) = delete;            ///< Disable copy constructor.
  Graphics &operator=(const Graphics &) = delete; ///< Disable copy assignment operator.

private:
  std::unique_ptr<GLFWwindow, decltype(&glfwDestroyWindow)> windowPtr; ///< Pointer to the GLFW window.
  std::pair<int, int> windowSize;                                      ///< Current window width and height.
  std::string windowTitle;                                             ///< Window title.
  glm::dvec2 lastMousePos;                                             ///< Last mouse position.
};

} // namespace proc_world::graphics
