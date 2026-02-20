#include "Generator.hpp"

#include <vector>

#define _USE_MATH_DEFINES

#include <math.h>

#include <fstream>
#include <glm/glm.hpp>
#include <iostream>

using glm::vec3;
using std::vector;

std::vector<vec3> generator::generatePlane(int divisions, float length) {
  std::vector<vec3> vertices;
  float divisionLength = length / divisions;
  float halfLength = length / 2.0f;

  for (int z = 0; z < divisions; ++z) {
    for (int x = 0; x < divisions; ++x) {
      // Coordenadas dos quatro vértices da célula atual
      float x0 = -halfLength + x * divisionLength;
      float z0 = -halfLength + z * divisionLength;
      float x1 = x0 + divisionLength;
      float z1 = z0 + divisionLength;

      // Triângulo 1
      vertices.push_back(vec3(x0, 0.0f, z0));  // Vértice inferior esquerdo
      vertices.push_back(vec3(x1, 0.0f, z0));  // Vértice inferior direito
      vertices.push_back(vec3(x1, 0.0f, z1));  // Vértice superior direito

      // Triângulo 2
      vertices.push_back(vec3(x0, 0.0f, z0));  // Vértice inferior esquerdo
      vertices.push_back(vec3(x1, 0.0f, z1));  // Vértice superior direito
      vertices.push_back(vec3(x0, 0.0f, z1));  // Vértice superior esquerdo
    }
  }

  return vertices;
}

std::vector<vec3> generator::generateBox(float size, int divisions) {
  std::vector<vec3> vertices;
  float devisionsSize = size / divisions;
  float halfSize = size / 2.0f;

  // Gerar as 6 faces da caixa
  for (int y = 0; y < divisions; ++y) {
    for (int x = 0; x < divisions; ++x) {
      float x0 = -halfSize + x * devisionsSize;
      float y0 = -halfSize + y * devisionsSize;
      float x1 = x0 + devisionsSize;
      float y1 = y0 + devisionsSize;

      // Face frontal (-Z)
      vertices.push_back(vec3(x0, y0, -halfSize));
      vertices.push_back(vec3(x1, y0, -halfSize));
      vertices.push_back(vec3(x1, y1, -halfSize));

      vertices.push_back(vec3(x0, y0, -halfSize));
      vertices.push_back(vec3(x1, y1, -halfSize));
      vertices.push_back(vec3(x0, y1, -halfSize));

      // Face traseira (+Z)
      vertices.push_back(vec3(x0, y0, halfSize));
      vertices.push_back(vec3(x1, y1, halfSize));
      vertices.push_back(vec3(x1, y0, halfSize));

      vertices.push_back(vec3(x0, y0, halfSize));
      vertices.push_back(vec3(x0, y1, halfSize));
      vertices.push_back(vec3(x1, y1, halfSize));

      // Face inferior (-Y)
      vertices.push_back(vec3(x0, -halfSize, y0));
      vertices.push_back(vec3(x1, -halfSize, y1));
      vertices.push_back(vec3(x1, -halfSize, y0));

      vertices.push_back(vec3(x0, -halfSize, y0));
      vertices.push_back(vec3(x0, -halfSize, y1));
      vertices.push_back(vec3(x1, -halfSize, y1));

      // Face superior (+Y)
      vertices.push_back(vec3(x0, halfSize, y0));
      vertices.push_back(vec3(x1, halfSize, y0));
      vertices.push_back(vec3(x1, halfSize, y1));

      vertices.push_back(vec3(x0, halfSize, y0));
      vertices.push_back(vec3(x1, halfSize, y1));
      vertices.push_back(vec3(x0, halfSize, y1));

      // Face esquerda (-X)
      vertices.push_back(vec3(-halfSize, y0, x0));
      vertices.push_back(vec3(-halfSize, y1, x1));
      vertices.push_back(vec3(-halfSize, y0, x1));

      vertices.push_back(vec3(-halfSize, y0, x0));
      vertices.push_back(vec3(-halfSize, y1, x0));
      vertices.push_back(vec3(-halfSize, y1, x1));

      // Face direita (+X)
      vertices.push_back(vec3(halfSize, y0, x0));
      vertices.push_back(vec3(halfSize, y0, x1));
      vertices.push_back(vec3(halfSize, y1, x1));

      vertices.push_back(vec3(halfSize, y0, x0));
      vertices.push_back(vec3(halfSize, y1, x1));
      vertices.push_back(vec3(halfSize, y1, x0));
    }
  }

  return vertices;
}

std::vector<vec3> generator::generateSpere(float radius, int slices,
                                           int stacks) {
  std::vector<vec3> vertices;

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

      // Triângulo 1
      vertices.push_back(vec3(x1, y1, z1));
      vertices.push_back(vec3(x2, y2, z1));
      vertices.push_back(vec3(x3, y3, z2));

      // Triângulo 2
      vertices.push_back(vec3(x2, y2, z1));
      vertices.push_back(vec3(x4, y4, z2));
      vertices.push_back(vec3(x3, y3, z2));
    }
  }

  return vertices;
}

std::vector<vec3> generator::generateCone(float radius, float height,
                                          int slices, int stacks) {
  std::vector<vec3> vertices;

  // Base do cone
  for (int i = 0; i < slices; ++i) {
    float angle1 = i * (2 * M_PI / slices);
    float angle2 = (i + 1) * (2 * M_PI / slices);

    float x1 = radius * cos(angle1);
    float z1 = radius * sin(angle1);
    float x2 = radius * cos(angle2);
    float z2 = radius * sin(angle2);

    // Triângulo da base (anti-horário para normais apontarem para fora)
    vertices.push_back(vec3(0.0f, 0.0f, 0.0f));  // Centro da base
    vertices.push_back(vec3(x1, 0.0f, z1));
    vertices.push_back(vec3(x2, 0.0f, z2));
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

      // Triângulo 1 (anti-horário)
      vertices.push_back(vec3(x1, stackHeight1, z1));
      vertices.push_back(vec3(x3, stackHeight2, z3));
      vertices.push_back(vec3(x2, stackHeight1, z2));

      // Triângulo 2 (anti-horário)
      vertices.push_back(vec3(x2, stackHeight1, z2));
      vertices.push_back(vec3(x3, stackHeight2, z3));
      vertices.push_back(vec3(x4, stackHeight2, z4));
    }
  }

  return vertices;
}

std::vector<vec3> generator::generateCylinder(float radius, float height,
                                              int slices, int stacks) {
  std::vector<vec3> vertices;

  // Base do cilindro
  for (int i = 0; i < slices; ++i) {
    float angle1 = i * (2 * M_PI / slices);
    float angle2 = (i + 1) * (2 * M_PI / slices);

    float x1 = radius * cos(angle1);
    float z1 = radius * sin(angle1);
    float x2 = radius * cos(angle2);
    float z2 = radius * sin(angle2);

    // Triângulo da base (anti-horário para normais apontarem para fora)
    vertices.push_back(vec3(0.0f, 0.0f, 0.0f));  // Centro da base
    vertices.push_back(vec3(x1, 0.0f, z1));
    vertices.push_back(vec3(x2, 0.0f, z2));
  }

  // Topo do cilindro
  for (int i = 0; i < slices; ++i) {
    float angle1 = i * (2 * M_PI / slices);
    float angle2 = (i + 1) * (2 * M_PI / slices);

    float x1 = radius * cos(angle1);
    float z1 = radius * sin(angle1);
    float x2 = radius * cos(angle2);
    float z2 = radius * sin(angle2);

    // Triângulo do topo (anti-horário para normais apontarem para fora)
    vertices.push_back(vec3(0.0f, height, 0.0f));  // Centro do topo
    vertices.push_back(vec3(x2, height, z2));
    vertices.push_back(vec3(x1, height, z1));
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

      // Triângulo 1 (anti-horário)
      vertices.push_back(vec3(x1, stackHeight1, z1));
      vertices.push_back(vec3(x1, stackHeight2, z1));
      vertices.push_back(vec3(x2, stackHeight1, z2));

      // Triângulo 2 (anti-horário)
      vertices.push_back(vec3(x2, stackHeight1, z2));
      vertices.push_back(vec3(x1, stackHeight2, z1));
      vertices.push_back(vec3(x2, stackHeight2, z2));
    }
  }

  return vertices;
}

std::vector<vec3> generator::generateTorus(float innerRadius, float outerRadius,
                                           int slices, int stacks) {
  std::vector<vec3> vertices;

  float tubeRadius = (outerRadius - innerRadius) / 2.0f;
  float centerRadius = (outerRadius + innerRadius) / 2.0f;

  for (int i = 0; i < stacks; ++i) {
    float stackAngle1 = i * (2 * M_PI / stacks);
    float stackAngle2 = (i + 1) * (2 * M_PI / stacks);

    for (int j = 0; j < slices; ++j) {
      float sliceAngle1 = j * (2 * M_PI / slices);
      float sliceAngle2 = (j + 1) * (2 * M_PI / slices);

      // Os 4 cantos do quad atual
      // Ponto = (centerRadius + tubeRadius*cos(slice)) nas direções do stack
      auto torusPoint = [&](float sa, float sla) -> vec3 {
        float r = centerRadius + tubeRadius * cos(sla);
        return vec3(r * cos(sa), r * sin(sa), tubeRadius * sin(sla));
      };

      vec3 p1 = torusPoint(stackAngle1, sliceAngle1);
      vec3 p2 = torusPoint(stackAngle2, sliceAngle1);
      vec3 p3 = torusPoint(stackAngle1, sliceAngle2);
      vec3 p4 = torusPoint(stackAngle2, sliceAngle2);

      // Triângulo 1 (virado para fora)
      vertices.push_back(p1);
      vertices.push_back(p2);
      vertices.push_back(p3);

      // Triângulo 2 (virado para fora)
      vertices.push_back(p2);
      vertices.push_back(p4);
      vertices.push_back(p3);
    }
  }

  return vertices;
}