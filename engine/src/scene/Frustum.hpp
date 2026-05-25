#pragma once

#include <glm/glm.hpp>

struct Plane {
  glm::vec3 normal;
  float distance;

  void normalize() {
    float length = glm::length(normal);
    if (length > 0.0001f) {
      normal /= length;
      distance /= length;
    }
  }

};

class Frustum {
 private:
  Plane planes[6];

 public:
  glm::vec3 corners[8];

  void extractGeometrically(const glm::vec3& camPos, const glm::vec3& camLook, const glm::vec3& camUp, float fov, float aspect, float nearDist, float farDist) {
    glm::vec3 d = glm::normalize(camLook - camPos);
    glm::vec3 r = glm::normalize(glm::cross(d, camUp));
    glm::vec3 u = glm::cross(r, d); // orthogonal up vector

    float tang = std::tan(fov * 3.14159265f / 180.0f * 0.5f);
    float hNear = nearDist * tang;
    float wNear = hNear * aspect;
    float hFar = farDist * tang;
    float wFar = hFar * aspect;

    glm::vec3 cNear = camPos + d * nearDist;
    glm::vec3 cFar = camPos + d * farDist;

    // 8 corners: Near plane
    corners[0] = cNear + u * hNear - r * wNear; // ntl
    corners[1] = cNear + u * hNear + r * wNear; // ntr
    corners[2] = cNear - u * hNear + r * wNear; // nbr
    corners[3] = cNear - u * hNear - r * wNear; // nbl
    // Far plane
    corners[4] = cFar + u * hFar - r * wFar; // ftl
    corners[5] = cFar + u * hFar + r * wFar; // ftr
    corners[6] = cFar - u * hFar + r * wFar; // fbr
    corners[7] = cFar - u * hFar - r * wFar; // fbl

    // Define 6 planes: normal + distance (norm * X + D = 0)
    // Near Plane
    planes[0].normal = d;
    planes[0].distance = -glm::dot(d, cNear);

    // Far Plane
    planes[1].normal = -d;
    planes[1].distance = -glm::dot(-d, cFar);

    // Left Plane
    planes[2].normal = glm::normalize(wNear * d + nearDist * r);
    planes[2].distance = -glm::dot(planes[2].normal, camPos);

    // Right Plane
    planes[3].normal = glm::normalize(wNear * d - nearDist * r);
    planes[3].distance = -glm::dot(planes[3].normal, camPos);

    // Top Plane
    planes[4].normal = glm::normalize(hNear * d - nearDist * u);
    planes[4].distance = -glm::dot(planes[4].normal, camPos);

    // Bottom Plane
    planes[5].normal = glm::normalize(hNear * d + nearDist * u);
    planes[5].distance = -glm::dot(planes[5].normal, camPos);

    for (int i = 0; i < 6; i++) {
      planes[i].normalize();
    }
  }

  bool isBoxInside(const glm::vec3& minB, const glm::vec3& maxB) const {
    for (int i = 0; i < 6; i++) {
      glm::vec3 positiveVertex = minB;
      if (planes[i].normal.x >= 0) positiveVertex.x = maxB.x;
      if (planes[i].normal.y >= 0) positiveVertex.y = maxB.y;
      if (planes[i].normal.z >= 0) positiveVertex.z = maxB.z;

      if (glm::dot(planes[i].normal, positiveVertex) + planes[i].distance < 0.0f) {
        return false;
      }
    }
    return true;
  }
};
