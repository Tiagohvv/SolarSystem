#include "engine/TextureManager.hpp"

#include <IL/il.h>
#include <iostream>

std::unordered_map<std::string, GLuint> TextureManager::textureCache;

GLuint TextureManager::loadTexture(const std::string& filename) {
  auto it = textureCache.find(filename);
  if (it != textureCache.end()) {
    return it->second;
  }

  ILuint imageID;
  ilGenImages(1, &imageID);
  ilBindImage(imageID);

  if (!ilLoadImage((ILstring)filename.c_str())) {
    std::cerr << "DevIL Error: Failed to load image " << filename << std::endl;
    ilDeleteImages(1, &imageID);
    return 0;
  }

  ilConvertImage(IL_RGBA, IL_UNSIGNED_BYTE);

  int width = ilGetInteger(IL_IMAGE_WIDTH);
  int height = ilGetInteger(IL_IMAGE_HEIGHT);
  unsigned char* data = ilGetData();

  GLuint texID;
  glGenTextures(1, &texID);
  glBindTexture(GL_TEXTURE_2D, texID);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA,
               GL_UNSIGNED_BYTE, data);
  glGenerateMipmap(GL_TEXTURE_2D);

  glBindTexture(GL_TEXTURE_2D, 0);
  ilDeleteImages(1, &imageID);

  textureCache[filename] = texID;
  return texID;
}

void TextureManager::clear() {
  for (auto const& [name, id] : textureCache) {
    glDeleteTextures(1, &id);
  }
  textureCache.clear();
}
