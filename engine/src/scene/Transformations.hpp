#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <GL/gl.h>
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

class PathTransform : public Transformation {
 private:
  float duration;
  bool align;
  std::vector<glm::vec3> points;

  void getCatmullRomPoint(float t, const glm::vec3& p0, const glm::vec3& p1,
                          const glm::vec3& p2, const glm::vec3& p3,
                          glm::vec3& pos, glm::vec3& deriv) const {
    // Matriz Catmull-Rom
    static const glm::mat4 M =
        glm::mat4(-0.5f, 1.0f, -0.5f, 0.0f,  // Col 0
                  1.5f, -2.5f, 0.0f, 1.0f,   // Col 1
                  -1.5f, 2.0f, 0.5f, 0.0f,   // Col 2
                  0.5f, -0.5f, 0.0f, 0.0f    // Col 3
        );

    // Vetores T e T'
    glm::vec4 T(t * t * t, t * t, t, 1.0f);
    glm::vec4 dT(3.0f * t * t, 2.0f * t, 1.0f, 0.0f);

    // Para cada x, y, z: A = M * P
    for (int i = 0; i < 3; ++i) {
      glm::vec4 P(p0[i], p1[i], p2[i], p3[i]);
      glm::vec4 A = M * P;

      pos[i] = glm::dot(A, T);     // pos = T * A
      deriv[i] = glm::dot(A, dT);  // deriv = T' * A
    }
  }

  void sampleSpline(float percentageOfPath, glm::vec3& pos, glm::vec3& deriv) const {
    int n = points.size();
    float t_scaled = percentageOfPath * n; // total indexes gone through
    int index = floor(t_scaled); // index currently in
    float t = t_scaled - index; // Percentage inside the segment of the index

    int i0 = (index + n - 1) % n;
    int i1 = (index + 0) % n; // Ponto atual
    int i2 = (index + 1) % n;
    int i3 = (index + 2) % n;

    getCatmullRomPoint(t, points[i0], points[i1], points[i2], points[i3], pos,
                       deriv);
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
      : duration(duration), align(align), points(pts) {}

  glm::mat4 apply(const glm::mat4& matrix, float time) const override {
    if (points.size() < 4) return matrix;

    drawPathVisual();

    // t global [0, 1]
    float percentageOfPath = time / duration;
    if (percentageOfPath > 1.0f) percentageOfPath = 1.0f;

    glm::vec3 pos, deriv;
    sampleSpline(percentageOfPath, pos, deriv);

    glm::mat4 res = glm::translate(glm::mat4(1.0f), pos);

    if (align) {
        glm::vec3 Zi = glm::normalize(deriv); // Zi = P'(t)
        glm::vec3 Up(0, 1, 0);
        
        // Prevenção de colinearidade
        if (glm::abs(glm::dot(Zi, Up)) > 0.999f) Up = glm::vec3(1, 0, 0);

        glm::vec3 Xi = glm::normalize(glm::cross(Zi, Up)); // Xi = Zi x Up
        glm::vec3 Yi = glm::normalize(glm::cross(Xi, Zi)); // Yi = Xi x Zi

        // Construção da matriz de rotação
        glm::mat4 rot = glm::mat4(1.0f);
        rot[0] = glm::vec4(Xi, 0.0f); // Col Xi
        rot[1] = glm::vec4(Yi, 0.0f); // Col Yi
        rot[2] = glm::vec4(Zi, 0.0f); // Col Zi
        
        res *= rot;
    }

    return matrix * res;
  }
};