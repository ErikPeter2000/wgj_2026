#include "proc_world/core/graphics/texture_factory.h"

#include <glad/glad.h>

using namespace proc_world;
using namespace proc_world::graphics;

utils::Result<Texture> TextureFactory::createEmptyTexture(uint32_t width,
                                                          uint32_t height,
                                                          TextureType type,
                                                          std::string_view name) {
  // Generate texture store
  uint32_t textureId;
  glGenTextures(1, &textureId);
  glBindTexture(GL_TEXTURE_2D, textureId);

  // Define texture format based on type
  GLenum internalFormat;
  GLenum format;
  GLenum wrap;
  uint8_t channels;
  switch (type) {
    case TextureType::RGB:
      internalFormat = GL_RGB;
      format = GL_RGB;
      channels = 3;
      wrap = GL_REPEAT;
      break;
    case TextureType::RGBA:
      internalFormat = GL_RGBA;
      format = GL_RGBA;
      channels = 4;
      wrap = GL_REPEAT;
      break;
    case TextureType::DEPTH:
      internalFormat = GL_DEPTH_COMPONENT;
      format = GL_DEPTH_COMPONENT;
      channels = 1;
      wrap = GL_CLAMP_TO_EDGE;
      break;
    default:
      return utils::Result<Texture>("Unsupported texture type");
  }

  // Allocate empty texture data
  glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, format, GL_UNSIGNED_BYTE, NULL);
  glGenerateMipmap(GL_TEXTURE_2D);

  // Set texture parameters
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap);

  // Unbind texture
  glBindTexture(GL_TEXTURE_2D, 0);

  // Create Texture object around the GLFW texture
  Texture texture = {
      .id = textureId,
      .channels = channels,
      .size = {width, height},
      .name = std::string(name),
      .type = type,
  };

  return utils::Result<Texture>(std::move(texture));
}

utils::Result<Texture> TextureFactory::loadFromMemory(const unsigned char *data,
                                                      uint32_t width,
                                                      uint32_t height,
                                                      uint8_t channels,
                                                      std::string_view name,
                                                      bool flip_vertical) {
  // Generate texture store
  uint32_t textureId;
  glGenTextures(1, &textureId);
  glBindTexture(GL_TEXTURE_2D, textureId);

  // Define texture format based on number of channels
  GLenum internalFormat;
  GLenum format;
  GLenum wrap = GL_REPEAT;
  TextureType type;
  switch (channels) {
    case 3:
      internalFormat = GL_RGB;
      format = GL_RGB;
      type = TextureType::RGB;
      break;
    case 4:
      internalFormat = GL_RGBA;
      format = GL_RGBA;
      type = TextureType::RGBA;
      break;
    default:
      return utils::Result<Texture>("Unsupported number of channels");
  }

  // Upload texture data
  glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, format, GL_UNSIGNED_BYTE, data);
  glGenerateMipmap(GL_TEXTURE_2D);

  // Set texture parameters
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap);

  // Unbind texture
  glBindTexture(GL_TEXTURE_2D, 0);

  // Create Texture object around the GLFW texture
  Texture texture = {
      .id = textureId,
      .channels = channels,
      .size = {width, height},
      .name = std::string(name),
      .type = type,
  };

  return utils::Result<Texture>(std::move(texture));
}

utils::Result<void> TextureFactory::resizeTexture(Texture &texture, uint32_t newWidth, uint32_t newHeight) {
  // Bind the texture
  glBindTexture(GL_TEXTURE_2D, texture.id);

  // Define texture format based on type
  GLenum internalFormat;
  GLenum format;
  switch (texture.type) {
    case TextureType::RGB:
      internalFormat = GL_RGB;
      format = GL_RGB;
      break;
    case TextureType::RGBA:
      internalFormat = GL_RGBA;
      format = GL_RGBA;
      break;
    case TextureType::DEPTH:
      internalFormat = GL_DEPTH_COMPONENT;
      format = GL_DEPTH_COMPONENT;
      break;
    default:
      return utils::Result<void>("Unsupported texture type");
  }

  // Reallocate texture data with new size
  glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, newWidth, newHeight, 0, format, GL_UNSIGNED_BYTE, NULL);

  // Unbind texture
  glBindTexture(GL_TEXTURE_2D, 0);

  // Update texture size
  texture.size = {newWidth, newHeight};

  return utils::Result<void>();
}
