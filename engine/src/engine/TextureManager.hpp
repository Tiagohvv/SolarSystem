#pragma once

#include <GL/glew.h>
#include <string>
#include <unordered_map>

class TextureManager {
 public:
  static GLuint loadTexture(const std::string& filename);
  static void clear();

 private:
  static std::unordered_map<std::string, GLuint> textureCache;
};
