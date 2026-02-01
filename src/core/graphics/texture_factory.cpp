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
  };

  return utils::Result<Texture>(std::move(texture));
}
