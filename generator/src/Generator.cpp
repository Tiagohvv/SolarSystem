#include "Generator.hpp"

#include <vector>

#define _USE_MATH_DEFINES

#include <math.h>

#include <glm/glm.hpp>

Model generator::generatePlane(float length, int divisions) {
  Model vertices;
  float divisionLength = length / divisions;
  float halfLength = length / 2.0f;

  for (int z = 0; z < divisions; ++z) {
    for (int x = 0; x < divisions; ++x) {
      float x0 = -halfLength + x * divisionLength;
      float z0 = -halfLength + z * divisionLength;
      float x1 = x0 + divisionLength;
      float z1 = z0 + divisionLength;

      glm::vec3 v1(x0, 0.0f, z0);
      glm::vec3 v2(x1, 0.0f, z1);
      glm::vec3 v3(x1, 0.0f, z0);
      glm::vec3 v4(x0, 0.0f, z1);


      vertices.vertexes.push_back(v1);
      vertices.vertexes.push_back(v2);
      vertices.vertexes.push_back(v3);
      vertices.vertexes.push_back(v4);


      vertices.indexes.push_back(vertices.vertexes.size() - 4);
      vertices.indexes.push_back(vertices.vertexes.size() - 2);
      vertices.indexes.push_back(vertices.vertexes.size() - 3);

      vertices.indexes.push_back(vertices.vertexes.size() - 4);
      vertices.indexes.push_back(vertices.vertexes.size() - 1);
      vertices.indexes.push_back(vertices.vertexes.size() - 2);



    }
  }

  return vertices;
}

Model generator::generateBox(float size, int divisions) {
  Model vertices;
  float divisionsSize = size / divisions;
  float halfSize = size / 2.0f;

  for (int y = 0; y < divisions; ++y) {
    for (int x = 0; x < divisions; ++x) {
      float x0 = -halfSize + x * divisionsSize;
      float y0 = -halfSize + y * divisionsSize;
      float x1 = x0 + divisionsSize;
      float y1 = y0 + divisionsSize;


      // Face frontal (+Z)
      glm::vec3 v1(x0, y0, halfSize);
      glm::vec3 v2(x1, y0, halfSize);
      glm::vec3 v3(x0, y1, halfSize);
      glm::vec3 v4(x1, y1, halfSize);

      vertices.vertexes.push_back(v1);
      vertices.vertexes.push_back(v2);
      vertices.vertexes.push_back(v3);
      vertices.vertexes.push_back(v4);


      vertices.indexes.push_back(vertices.vertexes.size() - 4);
      vertices.indexes.push_back(vertices.vertexes.size() - 3);
      vertices.indexes.push_back(vertices.vertexes.size() - 2);
      vertices.indexes.push_back(vertices.vertexes.size() - 2);
      vertices.indexes.push_back(vertices.vertexes.size() - 3);
      vertices.indexes.push_back(vertices.vertexes.size() - 1);

      // Face traseira (-Z)
      glm::vec3 v5(x0, y0, -halfSize);
      glm::vec3 v6(x0, y1, -halfSize);
      glm::vec3 v7(x1, y0, -halfSize);
      glm::vec3 v8(x1, y1, -halfSize);

      vertices.vertexes.push_back(v5);
      vertices.vertexes.push_back(v6);
      vertices.vertexes.push_back(v7);
      vertices.vertexes.push_back(v8);


      vertices.indexes.push_back(vertices.vertexes.size() - 4);
      vertices.indexes.push_back(vertices.vertexes.size() - 3);
      vertices.indexes.push_back(vertices.vertexes.size() - 2);
      vertices.indexes.push_back(vertices.vertexes.size() - 3);
      vertices.indexes.push_back(vertices.vertexes.size() - 1);
      vertices.indexes.push_back(vertices.vertexes.size() - 2);

      // Face inferior (-Y)
      glm::vec3 v9(x0, -halfSize, y0);
      glm::vec3 v10(x1, -halfSize, y0);
      glm::vec3 v11(x1, -halfSize, y1);
      glm::vec3 v12(x0, -halfSize, y1);


      vertices.vertexes.push_back(v9);
      vertices.vertexes.push_back(v10);
      vertices.vertexes.push_back(v11);
      vertices.vertexes.push_back(v12);


      vertices.indexes.push_back(vertices.vertexes.size() - 4);
      vertices.indexes.push_back(vertices.vertexes.size() - 3);
      vertices.indexes.push_back(vertices.vertexes.size() - 2);
      vertices.indexes.push_back(vertices.vertexes.size() - 4);
      vertices.indexes.push_back(vertices.vertexes.size() - 2);
      vertices.indexes.push_back(vertices.vertexes.size() - 1);

      // Face superior (+Y)
      glm::vec3 v13(x0, halfSize, y0);
      glm::vec3 v14(x1, halfSize, y0);
      glm::vec3 v15(x0, halfSize, y1);
      glm::vec3 v16(x1, halfSize, y1);

      vertices.vertexes.push_back(v13);
      vertices.vertexes.push_back(v14);
      vertices.vertexes.push_back(v15);
      vertices.vertexes.push_back(v16);

      vertices.indexes.push_back(vertices.vertexes.size() - 4);
      vertices.indexes.push_back(vertices.vertexes.size() - 2);
      vertices.indexes.push_back(vertices.vertexes.size() - 3);
      vertices.indexes.push_back(vertices.vertexes.size() - 3);
      vertices.indexes.push_back(vertices.vertexes.size() - 2);
      vertices.indexes.push_back(vertices.vertexes.size() - 1);

      // Face esquerda (-X)

      glm::vec3 v17(-halfSize, y0, x0);
      glm::vec3 v18(-halfSize, y0, x1);
      glm::vec3 v19(-halfSize, y1, x0);
      glm::vec3 v20(-halfSize, y1, x1);

      vertices.vertexes.push_back(v17);
      vertices.vertexes.push_back(v18);
      vertices.vertexes.push_back(v19);
      vertices.vertexes.push_back(v20);


      vertices.indexes.push_back(vertices.vertexes.size() - 4);
      vertices.indexes.push_back(vertices.vertexes.size() - 3);
      vertices.indexes.push_back(vertices.vertexes.size() - 2);
      vertices.indexes.push_back(vertices.vertexes.size() - 3);
      vertices.indexes.push_back(vertices.vertexes.size() - 1);
      vertices.indexes.push_back(vertices.vertexes.size() - 2);

      // Face direita (+X)

      glm::vec3 v21(halfSize, y0, x0);
      glm::vec3 v22(halfSize, y0, x1);
      glm::vec3 v23(halfSize, y1, x0);
      glm::vec3 v24(halfSize, y1, x1);

      vertices.vertexes.push_back(v21);
      vertices.vertexes.push_back(v22);
      vertices.vertexes.push_back(v23);
      vertices.vertexes.push_back(v24);

      vertices.indexes.push_back(vertices.vertexes.size() - 4);
      vertices.indexes.push_back(vertices.vertexes.size() - 2);
      vertices.indexes.push_back(vertices.vertexes.size() - 3);
      vertices.indexes.push_back(vertices.vertexes.size() - 2);
      vertices.indexes.push_back(vertices.vertexes.size() - 1);
      vertices.indexes.push_back(vertices.vertexes.size() - 3);

    }
  }
  return vertices;
}

Model generator::generateSphere(float radius, int slices,
                                                int stacks) {
  Model vertices;

  for (int i = 0; i < stacks; ++i) {
    float stackAngle1 =
        M_PI / 2 - i * (M_PI / stacks);  // Ângulo da stack atual
    float stackAngle2 =
        M_PI / 2 - (i + 1) * (M_PI / stacks);  // Ângulo da próxima stack

    float xy1 = radius * cos(stackAngle1);
    float z1 = radius * sin(stackAngle1);

    float xy2 = radius * cos(stackAngle2);
    float z2 = radius * sin(stackAngle2);

    for (int j = 0; j < slices; ++j) {
      float sliceAngle1 = j * (2 * M_PI / slices);  // Ângulo do slice atual
      float sliceAngle2 =
          (j + 1) * (2 * M_PI / slices);  // Ângulo do próximo slice

      float x1 = xy1 * cos(sliceAngle1);
      float y1 = xy1 * sin(sliceAngle1);

      float x2 = xy1 * cos(sliceAngle2);
      float y2 = xy1 * sin(sliceAngle2);

      float x3 = xy2 * cos(sliceAngle1);
      float y3 = xy2 * sin(sliceAngle1);

      float x4 = xy2 * cos(sliceAngle2);
      float y4 = xy2 * sin(sliceAngle2);

      glm::vec3 v1(x1, y1, z1);
      glm::vec3 v2(x2, y2, z1);
      glm::vec3 v3(x3, y3, z2);
      glm::vec3 v4(x4, y4, z2);

      vertices.vertexes.push_back(v1);
      vertices.vertexes.push_back(v2);
      vertices.vertexes.push_back(v3);
      vertices.vertexes.push_back(v4);

      vertices.indexes.push_back(vertices.vertexes.size() - 4);
      vertices.indexes.push_back(vertices.vertexes.size() - 2);
      vertices.indexes.push_back(vertices.vertexes.size() - 3);
      vertices.indexes.push_back(vertices.vertexes.size() - 3);
      vertices.indexes.push_back(vertices.vertexes.size() - 2);
      vertices.indexes.push_back(vertices.vertexes.size() - 1);

    }
  }

  return vertices;
}

Model generator::generateCone(float radius, float height,
                                               int slices, int stacks) {
  Model vertices;

  // Base do cone
  for (int i = 0; i < slices; ++i) {
    float angle1 = i * (2 * M_PI / slices);
    float angle2 = (i + 1) * (2 * M_PI / slices);

    float x1 = radius * cos(angle1);
    float z1 = radius * sin(angle1);
    float x2 = radius * cos(angle2);
    float z2 = radius * sin(angle2);

    glm::vec3 v1(0.0f, 0.0f, 0.0f);
    glm::vec3 v2(x1, 0.0f, z1);
    glm::vec3 v3(x2, 0.0f, z2);

    vertices.vertexes.push_back(v1);

    vertices.vertexes.push_back(v2);
    vertices.vertexes.push_back(v3);

    vertices.indexes.push_back(vertices.vertexes.size() - 3);
    vertices.indexes.push_back(vertices.vertexes.size() - 2);
    vertices.indexes.push_back(vertices.vertexes.size() - 1);
  }

  // Superfície lateral
  for (int i = 0; i < stacks; ++i) {
    float stackHeight1 = height * (i / (float)stacks);
    float stackHeight2 = height * ((i + 1) / (float)stacks);
    float stackRadius1 = radius * (1 - i / (float)stacks);
    float stackRadius2 = radius * (1 - (i + 1) / (float)stacks);

    for (int j = 0; j < slices; ++j) {
      float angle1 = j * (2 * M_PI / slices);
      float angle2 = (j + 1) * (2 * M_PI / slices);

      float x1 = stackRadius1 * cos(angle1);
      float z1 = stackRadius1 * sin(angle1);
      float x2 = stackRadius1 * cos(angle2);
      float z2 = stackRadius1 * sin(angle2);

      float x3 = stackRadius2 * cos(angle1);
      float z3 = stackRadius2 * sin(angle1);
      float x4 = stackRadius2 * cos(angle2);
      float z4 = stackRadius2 * sin(angle2);

      glm::vec3 v4(x1, stackHeight1, z1);
      glm::vec3 v5(x2, stackHeight1, z2);
      glm::vec3 v6(x3, stackHeight2, z3);
      glm::vec3 v7(x4, stackHeight2, z4);

      vertices.vertexes.push_back(v4);
      vertices.vertexes.push_back(v5);
      vertices.vertexes.push_back(v6);
      vertices.vertexes.push_back(v7);

      vertices.indexes.push_back(vertices.vertexes.size() - 4);
      vertices.indexes.push_back(vertices.vertexes.size() - 2);
      vertices.indexes.push_back(vertices.vertexes.size() - 3);
      vertices.indexes.push_back(vertices.vertexes.size() - 3);
      vertices.indexes.push_back(vertices.vertexes.size() - 2);
      vertices.indexes.push_back(vertices.vertexes.size() - 1);
    }
  }

  return vertices;
}

Model generator::generateCylinder(float radius, float height,
                                                   int slices, int stacks) {
  Model vertices;

  // Base do cilindro
  for (int i = 0; i < slices; ++i) {
    float angle1 = i * (2 * M_PI / slices);
    float angle2 = (i + 1) * (2 * M_PI / slices);

    float x1 = radius * cos(angle1);
    float z1 = radius * sin(angle1);
    float x2 = radius * cos(angle2);
    float z2 = radius * sin(angle2);

    glm::vec3 v1(0.0f, 0.0f, 0.0f);
    glm::vec3 v2(x1, 0.0f, z1);
    glm::vec3 v3(x2, 0.0f, z2);

    vertices.vertexes.push_back(v1);
    vertices.vertexes.push_back(v2);
    vertices.vertexes.push_back(v3);

    vertices.indexes.push_back(vertices.vertexes.size() - 3);
    vertices.indexes.push_back(vertices.vertexes.size() - 2);
    vertices.indexes.push_back(vertices.vertexes.size() - 1);
  }

  // Topo do cilindro
  for (int i = 0; i < slices; ++i) {
    float angle1 = i * (2 * M_PI / slices);
    float angle2 = (i + 1) * (2 * M_PI / slices);

    float x1 = radius * cos(angle1);
    float z1 = radius * sin(angle1);
    float x2 = radius * cos(angle2);
    float z2 = radius * sin(angle2);

    glm::vec3 v4(0.0f, height, 0.0f);
    glm::vec3 v5(x1, height, z1);
    glm::vec3 v6(x2, height, z2);

    vertices.vertexes.push_back(v4);
    vertices.vertexes.push_back(v5);
    vertices.vertexes.push_back(v6);

    vertices.indexes.push_back(vertices.vertexes.size() - 3);
    vertices.indexes.push_back(vertices.vertexes.size() - 2);
    vertices.indexes.push_back(vertices.vertexes.size() - 1);
  }

  // Superfície lateral
  for (int i = 0; i < stacks; ++i) {
    float stackHeight1 = height * (i / (float)stacks);
    float stackHeight2 = height * ((i + 1) / (float)stacks);

    for (int j = 0; j < slices; ++j) {
      float angle1 = j * (2 * M_PI / slices);
      float angle2 = (j + 1) * (2 * M_PI / slices);

      float x1 = radius * cos(angle1);
      float z1 = radius * sin(angle1);
      float x2 = radius * cos(angle2);
      float z2 = radius * sin(angle2);

      glm::vec3 v7(x1, stackHeight1, z1);
      glm::vec3 v8(x2, stackHeight1, z2);
      glm::vec3 v9(x1, stackHeight2, z1);
      glm::vec3 v10(x2, stackHeight2, z2);

      vertices.vertexes.push_back(v7);
      vertices.vertexes.push_back(v8);
      vertices.vertexes.push_back(v9);
      vertices.vertexes.push_back(v10);

      vertices.indexes.push_back(vertices.vertexes.size() - 4);
      vertices.indexes.push_back(vertices.vertexes.size() - 2);
      vertices.indexes.push_back(vertices.vertexes.size() - 3);
      vertices.indexes.push_back(vertices.vertexes.size() - 3);
      vertices.indexes.push_back(vertices.vertexes.size() - 2);
      vertices.indexes.push_back(vertices.vertexes.size() - 1);

    }
  }

  return vertices;
}

Model generator::generateTorus(float innerRadius,
                                                float outerRadius, int slices,
                                                int stacks) {
  Model vertices;

  float tubeRadius = (outerRadius - innerRadius) / 2.0f;
  float centerRadius = (outerRadius + innerRadius) / 2.0f;

  for (int i = 0; i < stacks; ++i) {
    float stackAngle1 = i * (2 * M_PI / stacks);
    float stackAngle2 = (i + 1) * (2 * M_PI / stacks);

    for (int j = 0; j < slices; ++j) {
      float sliceAngle1 = j * (2 * M_PI / slices);
      float sliceAngle2 = (j + 1) * (2 * M_PI / slices);

      auto torusPoint = [&](float sa, float sla) -> glm::vec3 {
        float r = centerRadius + tubeRadius * cos(sla);
        return glm::vec3(r * cos(sa), r * sin(sa), tubeRadius * sin(sla));
      };

      glm::vec3 p1 = torusPoint(stackAngle1, sliceAngle1);
      glm::vec3 p2 = torusPoint(stackAngle2, sliceAngle1);
      glm::vec3 p3 = torusPoint(stackAngle1, sliceAngle2);
      glm::vec3 p4 = torusPoint(stackAngle2, sliceAngle2);

      vertices.vertexes.push_back(p1);
      vertices.vertexes.push_back(p2);
      vertices.vertexes.push_back(p3);
      vertices.vertexes.push_back(p4);

      vertices.indexes.push_back(vertices.vertexes.size() - 4);
      vertices.indexes.push_back(vertices.vertexes.size() - 3);
      vertices.indexes.push_back(vertices.vertexes.size() - 2);

      vertices.indexes.push_back(vertices.vertexes.size() - 3);
      vertices.indexes.push_back(vertices.vertexes.size() - 1);
      vertices.indexes.push_back(vertices.vertexes.size() - 2);

    }
  }

  return vertices;
}
