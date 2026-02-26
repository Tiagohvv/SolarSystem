#pragma once
#include <glm/glm.hpp>
#include <vector>

namespace generator {
std::vector<glm::vec3> generatePlane(float length, int divisions);
std::vector<glm::vec3> generateBox(float size, int divisions);
std::vector<glm::vec3> generateSpere(float radius, int slices, int stacks);
std::vector<glm::vec3> generateCone(float radius, float height, int slices,
                                    int stacks);
std::vector<glm::vec3> generateCylinder(float radius, float height, int slices,
                                        int stacks);
std::vector<glm::vec3> generateTorus(float outerRadius, float innerRadius,
                                     int slices, int stacks);
}  // namespace generator
