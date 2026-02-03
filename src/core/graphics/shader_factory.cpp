#include "proc_world/core/graphics/shader_factory.h"

#include <format>
#include <fstream>
#include <glad/glad.h>
#include <string>

using namespace proc_world;
using namespace proc_world::graphics;

utils::Result<Shader> ShaderFactory::createShaderFromFiles(std::string_view shaderName,
                                                           std::string_view vertexPath,
                                                           std::string_view fragmentPath) {
  // Read vertex shader source from file
  std::string vertexSource;
  std::ifstream vertexFile(vertexPath.data());
  if (!vertexFile.is_open()) {
    return utils::Result<Shader>(std::format("Failed to open vertex shader file: {}", vertexPath));
  }
  vertexSource.assign((std::istreambuf_iterator<char>(vertexFile)), std::istreambuf_iterator<char>());
  vertexFile.close();

  // Read fragment shader source from file
  std::string fragmentSource;
  std::ifstream fragmentFile(fragmentPath.data());
  if (!fragmentFile.is_open()) {
    return utils::Result<Shader>(std::format("Failed to open fragment shader file: {}", fragmentPath));
  }
  fragmentSource.assign((std::istreambuf_iterator<char>(fragmentFile)), std::istreambuf_iterator<char>());
  fragmentFile.close();

  // Create shader from source
  return createShaderFromSource(shaderName, vertexSource, fragmentSource);
}

utils::Result<Shader> ShaderFactory::createShaderFromSource(std::string_view shaderName,
                                                            std::string_view vertexSource,
                                                            std::string_view fragmentSource) {
  // Create shader program
  GLuint programId = glCreateProgram();
  if (programId == 0) {
    return utils::Result<Shader>("Failed to create shader program");
  }

  // Compile vertex shader
  GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
  const char *vertexSourceCStr = vertexSource.data();
  glShaderSource(vertexShader, 1, &vertexSourceCStr, nullptr);
  glCompileShader(vertexShader);

  // Check vertex shader compilation status
  GLint success;
  glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
  if (!success) {
    char infoLog[512];
    glGetShaderInfoLog(vertexShader, 512, nullptr, infoLog);
    glDeleteShader(vertexShader);
    glDeleteProgram(programId);
    return utils::Result<Shader>(std::format("Vertex shader compilation failed: {}", infoLog));
  }

  // Compile fragment shader
  GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
  const char *fragmentSourceCStr = fragmentSource.data();
  glShaderSource(fragmentShader, 1, &fragmentSourceCStr, nullptr);
  glCompileShader(fragmentShader);

  // Check fragment shader compilation status
  glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
  if (!success) {
    char infoLog[512];
    glGetShaderInfoLog(fragmentShader, 512, nullptr, infoLog);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    glDeleteProgram(programId);
    return utils::Result<Shader>(std::format("Fragment shader compilation failed: {}", infoLog));
  }

  // Attach shaders to program and link
  glAttachShader(programId, vertexShader);
  glAttachShader(programId, fragmentShader);
  glLinkProgram(programId);

  // Check linking status
  glGetProgramiv(programId, GL_LINK_STATUS, &success);
  if (!success) {
    char infoLog[512];
    glGetProgramInfoLog(programId, 512, nullptr, infoLog);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    glDeleteProgram(programId);
    return utils::Result<Shader>(std::format("Shader program linking failed: {}",
                                             infoLog));
  }

  // Clean up shaders as they are no longer needed after linking
  glDeleteShader(vertexShader);
  glDeleteShader(fragmentShader);

  return utils::Result<Shader>(Shader(programId, shaderName));
}
