#pragma once
#include <glm/glm.hpp>
#include <string>
#include <vector>

struct Vertex {
  glm::vec3 pos;
  glm::vec3 normal;
  glm::vec2 uv;
};

struct Model {
  std::vector<Vertex> vertexes;
  std::vector<unsigned int> indexes;
};

namespace generator {
Model generatePlane(float length, int divisions);
Model generateBox(float size, int divisions);
Model generateSphere(float radius, int slices, int stacks);
Model generateCone(float radius, float height, int slices, int stacks);
Model generateCylinder(float radius, float height, int slices, int stacks);
Model generateTorus(float outerRadius, float innerRadius, int slices,
                    int stacks);
Model generateBezierSurface(const std::string& patchFile, int tessellation);
}  // namespace generator
