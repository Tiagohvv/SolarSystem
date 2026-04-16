#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>

/**
 * @brief Base class for all scene transformations (Translate, Rotate, Scale).
 */
class Transformation {
 public:
  virtual ~Transformation() = default;

  /**
   * @brief Applies the transformation to a matrix based on the current time.
   * @param matrix The incoming model matrix.
   * @param time The elapsed time in seconds.
   * @return The transformed matrix.
   */
  virtual glm::mat4 apply(const glm::mat4& matrix, float time) const = 0;
};

class RotateTransform : public Transformation {
 private:
  float angle;     // Fixed angle
  float duration;  // Seconds for a full 360 rotation (0 if static)
  glm::vec3 axis;

 public:
  RotateTransform(float angle, float duration, glm::vec3 axis)
      : angle(angle), duration(duration), axis(axis) {}

  glm::mat4 apply(const glm::mat4& matrix, float time) const override {
    float finalAngle = angle;
    if (duration > 0) {
      finalAngle = (time / duration) * 360.0f;
    }
    return glm::rotate(matrix, glm::radians(finalAngle), axis);
  }
};

class ScaleTransform : public Transformation {
 private:
  glm::vec3 scale;

 public:
  ScaleTransform(glm::vec3 scale) : scale(scale) {}

  glm::mat4 apply(const glm::mat4& matrix, float time) const override {
    return glm::scale(matrix, scale);
  }
};

class TranslateTransform : public Transformation {
  private:
  glm::vec3 translation;

  public:
  TranslateTransform(glm::vec3 translation) : translation(translation) {}
   
  glm::mat4 apply(const glm::mat4& matrix, float time) const override {
    return glm::translate(matrix, translation);
  }
};
  
// Note: Catmull-Rom will be a separate specialized class.