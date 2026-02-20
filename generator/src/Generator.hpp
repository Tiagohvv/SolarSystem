#pragma once
#include <glm/glm.hpp>
#include <vector>

using glm::vec3;

namespace generator {
std::vector<vec3> generatePlane(int divisions, float length);
std::vector<vec3> generateBox(float size, int divisions);
std::vector<vec3> generateSpere(float radius, int slices, int stacks);
std::vector<vec3> generateCone(float radius, float height, int slices,
                               int stacks);
std::vector<vec3> generateCylinder(float radius, float height, int slices,
                                   int stacks);
std::vector<vec3> generateTorus(float outerRadius, float innerRadius,
                                int slices, int stacks);
}  // namespace generator
