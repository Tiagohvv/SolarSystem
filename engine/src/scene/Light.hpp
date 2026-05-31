#pragma once

#include <glm/glm.hpp>

enum class LightType {
  Point,
  Directional,
  Spotlight,
};

struct Light {
  LightType type = LightType::Point;
  glm::vec3 position = glm::vec3(0.0f);
  glm::vec3 direction = glm::vec3(0.0f, -1.0f, 0.0f);
  float cutoff = 45.0f;
};
