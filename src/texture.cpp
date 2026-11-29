#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>

#include "texture.hpp"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

Texture::Texture(const char* path) {
  int width, height, channels;
  std::cerr << path << '\n';

  stbi_set_flip_vertically_on_load(true);

  unsigned char* data = stbi_load(path, &width, &height, &channels, 0);

  if (!data) {
    std::cerr << "Failed to load texture: " << path << '\n';

    return;
  }

  GLenum format = channels == 4 ? GL_RGBA :
                  channels == 3 ? GL_RGB :
                  channels == 1 ? GL_RED : 0;

  if (format == 0) {
    stbi_image_free(data);

    return;
  }

  glGenTextures(1, &id);

  glBindTexture(GL_TEXTURE_2D, id);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

  glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);

  glGenerateMipmap(GL_TEXTURE_2D);

  stbi_image_free(data);
}

void Texture::bind(unsigned int slot) const {
  glActiveTexture(GL_TEXTURE0 + slot);
  glBindTexture(GL_TEXTURE_2D, id);
}

