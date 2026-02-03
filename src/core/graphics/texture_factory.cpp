#include "proc_world/core/graphics/texture_factory.h"

#include <glad/glad.h>

using namespace proc_world;
using namespace proc_world::graphics;

utils::Result<Texture> TextureFactory::createEmptyTexture(uint32_t width, uint32_t height, TextureType type, std::string_view name) {
  uint32_t textureId;
  glGenTextures(1, &textureId);
  glBindTexture(GL_TEXTURE_2D, textureId);

  GLenum internalFormat;
  GLenum format;
  uint8_t channels;
  switch (type) {
    case TextureType::RGB:
      internalFormat = GL_RGB;
      format = GL_RGB;
      channels = 3;
      break;
    case TextureType::RGBA:
      internalFormat = GL_RGBA;
      format = GL_RGBA;
      channels = 4;
      break;
    case TextureType::DEPTH:
      internalFormat = GL_DEPTH_COMPONENT;
      format = GL_DEPTH_COMPONENT;
      channels = 1;
      break;
    default:
      return utils::Result<Texture>("Unsupported texture type");
  }

  glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, format, GL_UNSIGNED_BYTE, NULL);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

  glBindTexture(GL_TEXTURE_2D, 0);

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
  glBindTexture(GL_TEXTURE_2D, texture.id);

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

  glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, newWidth, newHeight, 0, format, GL_UNSIGNED_BYTE, NULL);

  glBindTexture(GL_TEXTURE_2D, 0);

  texture.size = {newWidth, newHeight};

  return utils::Result<void>();
}
