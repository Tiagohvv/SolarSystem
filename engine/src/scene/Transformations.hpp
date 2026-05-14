#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <GL/glew.h>
#include <vector>
#include <cmath>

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

class PathTransform : public Transformation {
 private:
  float duration;
  bool align;
  std::vector<glm::vec3> points;
  std::vector<std::array<glm::vec4, 3>> segmentCoefficients;

  void precomputeCoefficients() {
    int n = points.size();
    segmentCoefficients.resize(n);

    // Matriz Catmull-Rom
    static const glm::mat4 M =
        glm::mat4(-0.5f, 1.0f, -0.5f, 0.0f,  // Col 0
                  1.5f, -2.5f, 0.0f, 1.0f,   // Col 1
                  -1.5f, 2.0f, 0.5f, 0.0f,   // Col 2
                  0.5f, -0.5f, 0.0f, 0.0f    // Col 3
        );

    for (int i = 0; i < n; ++i) {
      int i0 = (i + n - 1) % n;
      int i1 = (i + 0) % n;
      int i2 = (i + 1) % n;
      int i3 = (i + 2) % n;

      for (int j = 0; j < 3; ++j) {
        glm::vec4 P(points[i0][j], points[i1][j], points[i2][j], points[i3][j]);
        segmentCoefficients[i][j] = M * P;
      }
    }
  }

  void getCatmullRomPoint(float t, int index, glm::vec3& pos,
                          glm::vec3& deriv) const {
    // Vetores T e T'
    glm::vec4 T(t * t * t, t * t, t, 1.0f);
    glm::vec4 dT(3.0f * t * t, 2.0f * t, 1.0f, 0.0f);

    // Para cada x, y, z: A = M * 
    for (int i = 0; i < 3; ++i) {
      const glm::vec4& A = segmentCoefficients[index][i];

      pos[i] = glm::dot(A, T);     // pos = T * A
      deriv[i] = glm::dot(A, dT);  // deriv = T' * A
    }
  }

  void sampleSpline(float percentageOfPath, glm::vec3& pos,
                    glm::vec3& deriv) const {
    int n = points.size();
    float t_scaled = percentageOfPath * n;  // total indexes gone through
    int index = floor(t_scaled);            // index currently in
    float t = t_scaled - index;  // Percentage inside the segment of the index

    getCatmullRomPoint(t, index % n, pos, deriv);
  }

 public:
  // Only for part 3 of the project
  void drawPathVisual() const {
    if (points.size() < 4) return;

    glColor3f(0.5f, 0.5f, 0.5f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 100; ++i) {
      glm::vec3 p, d;
      sampleSpline((float)i / 100.0f, p, d);
      glVertex3fv(&p[0]);
    }
    glEnd();
  }
  PathTransform(float duration, bool align, std::vector<glm::vec3> pts)
      : duration(duration), align(align), points(pts) {
    precomputeCoefficients();
  }

  glm::mat4 apply(const glm::mat4& matrix, float time) const override {
    if (points.size() < 4) return matrix;

    drawPathVisual();

    // t global [0, 1]
    float percentageOfPath = 0.0f;
    if (duration > 0) {
        percentageOfPath = fmod(time, duration) / duration;
    }

    glm::vec3 pos, deriv;
    sampleSpline(percentageOfPath, pos, deriv);

    glm::mat4 res = glm::translate(glm::mat4(1.0f), pos);

    if (align) {
        glm::vec3 X = glm::normalize(deriv); // Frente
        glm::vec3 Up(0, 1, 0);
        // Prevenir valores impossiveis
        if (glm::abs(glm::dot(X, Up)) > 0.999f) Up = glm::vec3(1, 0, 0);

        glm::vec3 Z = glm::normalize(glm::cross(X, Up));
        glm::vec3 Y = glm::normalize(glm::cross(Z, X));

        // Construção da matriz de rotação
        glm::mat4 rot = glm::mat4(1.0f);
        rot[0] = glm::vec4(X, 0.0f);
        rot[1] = glm::vec4(Y, 0.0f);
        rot[2] = glm::vec4(Z, 0.0f);
        
        res *= rot;
    }

    return matrix * res;
  }
};