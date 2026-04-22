#include "Generator.hpp"

#include <vector>

#define _USE_MATH_DEFINES

#include <math.h>

#include <glm/glm.hpp>
#include <fstream>
#include <sstream>
#include <array>
#include <iostream>

int addVertex(std::vector<glm::vec3>& vertices, const glm::vec3& v) {
  for (size_t i = 0; i < vertices.size(); i++) {
    if (vertices[i] == v) {
      return i;
    }
  }
  vertices.push_back(v);
  return vertices.size() - 1;
}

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

      int indice1 = addVertex(vertices.vertexes, v1);
      int indice2 = addVertex(vertices.vertexes, v2);
      int indice3 = addVertex(vertices.vertexes, v3);
      int indice4 = addVertex(vertices.vertexes, v4);

      vertices.indexes.push_back(indice1);
      vertices.indexes.push_back(indice4);
      vertices.indexes.push_back(indice2);

      vertices.indexes.push_back(indice1);
      vertices.indexes.push_back(indice2);
      vertices.indexes.push_back(indice3);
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

      int indice1 = addVertex(vertices.vertexes, v1);
      int indice2 = addVertex(vertices.vertexes, v2);
      int indice3 = addVertex(vertices.vertexes, v3);
      int indice4 = addVertex(vertices.vertexes, v4);

      vertices.indexes.push_back(indice1);
      vertices.indexes.push_back(indice2);
      vertices.indexes.push_back(indice3);
      vertices.indexes.push_back(indice3);
      vertices.indexes.push_back(indice2);
      vertices.indexes.push_back(indice4);

      // Face traseira (-Z)
      glm::vec3 v5(x0, y0, -halfSize);
      glm::vec3 v6(x0, y1, -halfSize);
      glm::vec3 v7(x1, y0, -halfSize);
      glm::vec3 v8(x1, y1, -halfSize);

      int indice5 = addVertex(vertices.vertexes, v5);
      int indice6 = addVertex(vertices.vertexes, v6);
      int indice7 = addVertex(vertices.vertexes, v7);
      int indice8 = addVertex(vertices.vertexes, v8);

      vertices.indexes.push_back(indice5);
      vertices.indexes.push_back(indice6);
      vertices.indexes.push_back(indice7);
      vertices.indexes.push_back(indice6);
      vertices.indexes.push_back(indice8);
      vertices.indexes.push_back(indice7);

      // Face inferior (-Y)
      glm::vec3 v9(x0, -halfSize, y0);
      glm::vec3 v10(x1, -halfSize, y0);
      glm::vec3 v11(x1, -halfSize, y1);
      glm::vec3 v12(x0, -halfSize, y1);

      int indice9 = addVertex(vertices.vertexes, v9);
      int indice10 = addVertex(vertices.vertexes, v10);
      int indice11 = addVertex(vertices.vertexes, v11);
      int indice12 = addVertex(vertices.vertexes, v12);

      vertices.indexes.push_back(indice9);
      vertices.indexes.push_back(indice10);
      vertices.indexes.push_back(indice11);
      vertices.indexes.push_back(indice9);
      vertices.indexes.push_back(indice11);
      vertices.indexes.push_back(indice12);

      // Face superior (+Y)
      glm::vec3 v13(x0, halfSize, y0);
      glm::vec3 v14(x1, halfSize, y0);
      glm::vec3 v15(x0, halfSize, y1);
      glm::vec3 v16(x1, halfSize, y1);

      int indice13 = addVertex(vertices.vertexes, v13);
      int indice14 = addVertex(vertices.vertexes, v14);
      int indice15 = addVertex(vertices.vertexes, v15);
      int indice16 = addVertex(vertices.vertexes, v16);

      vertices.indexes.push_back(indice13);
      vertices.indexes.push_back(indice15);
      vertices.indexes.push_back(indice14);
      vertices.indexes.push_back(indice14);
      vertices.indexes.push_back(indice15);
      vertices.indexes.push_back(indice16);

      // Face esquerda (-X)

      glm::vec3 v17(-halfSize, y0, x0);
      glm::vec3 v18(-halfSize, y0, x1);
      glm::vec3 v19(-halfSize, y1, x0);
      glm::vec3 v20(-halfSize, y1, x1);

      int indice17 = addVertex(vertices.vertexes, v17);
      int indice18 = addVertex(vertices.vertexes, v18);
      int indice19 = addVertex(vertices.vertexes, v19);
      int indice20 = addVertex(vertices.vertexes, v20);

      vertices.indexes.push_back(indice17);
      vertices.indexes.push_back(indice18);
      vertices.indexes.push_back(indice19);
      vertices.indexes.push_back(indice18);
      vertices.indexes.push_back(indice20);
      vertices.indexes.push_back(indice19);

      // Face direita (+X)

      glm::vec3 v21(halfSize, y0, x0);
      glm::vec3 v22(halfSize, y0, x1);
      glm::vec3 v23(halfSize, y1, x0);
      glm::vec3 v24(halfSize, y1, x1);

      int indice21 = addVertex(vertices.vertexes, v21);
      int indice22 = addVertex(vertices.vertexes, v22);
      int indice23 = addVertex(vertices.vertexes, v23);
      int indice24 = addVertex(vertices.vertexes, v24);

      vertices.indexes.push_back(indice21);
      vertices.indexes.push_back(indice23);
      vertices.indexes.push_back(indice22);
      vertices.indexes.push_back(indice23);
      vertices.indexes.push_back(indice24);
      vertices.indexes.push_back(indice22);
    }
  }
  return vertices;
}

Model generator::generateSphere(float radius, int slices, int stacks) {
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

      int indice1 = addVertex(vertices.vertexes, v1);
      int indice2 = addVertex(vertices.vertexes, v2);
      int indice3 = addVertex(vertices.vertexes, v3);
      int indice4 = addVertex(vertices.vertexes, v4);

      vertices.indexes.push_back(indice1);
      vertices.indexes.push_back(indice3);
      vertices.indexes.push_back(indice2);
      vertices.indexes.push_back(indice2);
      vertices.indexes.push_back(indice3);
      vertices.indexes.push_back(indice4);
    }
  }

  return vertices;
}

Model generator::generateCone(float radius, float height, int slices,
                              int stacks) {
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

    int indice1 = addVertex(vertices.vertexes, v1);
    int indice2 = addVertex(vertices.vertexes, v2);
    int indice3 = addVertex(vertices.vertexes, v3);

    vertices.indexes.push_back(indice1);
    vertices.indexes.push_back(indice2);
    vertices.indexes.push_back(indice3);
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

      int indice4 = addVertex(vertices.vertexes, v4);
      int indice5 = addVertex(vertices.vertexes, v5);
      int indice6 = addVertex(vertices.vertexes, v6);
      int indice7 = addVertex(vertices.vertexes, v7);

      vertices.indexes.push_back(indice4);
      vertices.indexes.push_back(indice6);
      vertices.indexes.push_back(indice5);
      vertices.indexes.push_back(indice5);
      vertices.indexes.push_back(indice6);
      vertices.indexes.push_back(indice7);
    }
  }

  return vertices;
}

Model generator::generateCylinder(float radius, float height, int slices,
                                  int stacks) {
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

    int indice1 = addVertex(vertices.vertexes, v1);
    int indice2 = addVertex(vertices.vertexes, v2);
    int indice3 = addVertex(vertices.vertexes, v3);

    vertices.indexes.push_back(indice1);
    vertices.indexes.push_back(indice2);
    vertices.indexes.push_back(indice3);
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

    int indice4 = addVertex(vertices.vertexes, v4);
    int indice5 = addVertex(vertices.vertexes, v5);
    int indice6 = addVertex(vertices.vertexes, v6);

    vertices.indexes.push_back(indice6);
    vertices.indexes.push_back(indice5);
    vertices.indexes.push_back(indice4);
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

      int indice7 = addVertex(vertices.vertexes, v7);
      int indice8 = addVertex(vertices.vertexes, v8);
      int indice9 = addVertex(vertices.vertexes, v9);
      int indice10 = addVertex(vertices.vertexes, v10);

      vertices.indexes.push_back(indice7);
      vertices.indexes.push_back(indice9);
      vertices.indexes.push_back(indice8);
      vertices.indexes.push_back(indice8);
      vertices.indexes.push_back(indice9);
      vertices.indexes.push_back(indice10);
    }
  }

  return vertices;
}

Model generator::generateTorus(float innerRadius, float outerRadius, int slices,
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

      int indice1 = addVertex(vertices.vertexes, p1);
      int indice2 = addVertex(vertices.vertexes, p2);
      int indice3 = addVertex(vertices.vertexes, p3);
      int indice4 = addVertex(vertices.vertexes, p4);

      vertices.indexes.push_back(indice1);
      vertices.indexes.push_back(indice2);
      vertices.indexes.push_back(indice3);

      vertices.indexes.push_back(indice2);
      vertices.indexes.push_back(indice4);
      vertices.indexes.push_back(indice3);
    }
  }

  return vertices;
}

/**
 * @brief Computes a point on a Bezier patch given precomputed coefficient matrices.
 *
 * Evaluates B(u, v) = U * C * V^T, where C = M * P * M^T was precomputed per patch.
 *
 * @param u Parameter in [0, 1] along the u axis.
 * @param v Parameter in [0, 1] along the v axis.
 * @param CX Coefficient matrix for the X component.
 * @param CY Coefficient matrix for the Y component.
 * @param CZ Coefficient matrix for the Z component.
 * @return glm::vec3 The 3D point on the surface.
 */
static glm::vec3 getBezierPoint(float u, float v,
                                 const glm::mat4& CX,
                                 const glm::mat4& CY,
                                 const glm::mat4& CZ) {
  glm::vec4 U(u * u * u, u * u, u, 1.0f);
  glm::vec4 V(v * v * v, v * v, v, 1.0f);
  return glm::vec3(glm::dot(U, CX * V), glm::dot(U, CY * V),
                   glm::dot(U, CZ * V));
}

/**
 * @brief Generates a 3D model of a Bezier surface from a patch file.
 *
 * @param patchFile The path to the patch file.
 * @param tessellation The number of subdivisions along each axis for each
 * patch.
 * @return Model A model object containing the generated vertices and indices.
 */
Model generator::generateBezierSurface(const std::string& patchFile,
                                       int tessellation) {
  Model model;

  std::ifstream file(patchFile);
  if (!file.is_open()) {
    std::cerr << "Error: Could not open patch file " << patchFile << std::endl;
    return model;
  }

  int numPatches;
  file >> numPatches; // Read the number of patches

  std::vector<std::vector<int>> patches(numPatches, std::vector<int>(16)); // Matrix
  for (int i = 0; i < numPatches; ++i) { // Parse
    for (int j = 0; j < 16; ++j) {
      file >> patches[i][j];
      if (j < 15) {
        char comma;
        file >> comma;
      }
    }
  }

  int numControlPoints;
  file >> numControlPoints; // Read Control Points

  std::vector<glm::vec3> controlPoints(numControlPoints);
  for (int i = 0; i < numControlPoints; ++i) { // Parse
    char comma;
    file >> controlPoints[i].x >> comma >> controlPoints[i].y >> comma >>
        controlPoints[i].z;
  }

  file.close();

  // Bezier matrix
  glm::mat4 M = glm::mat4(
    -1,  3, -3,  1, // Col 0
     3, -6,  3,  0, // Col 1
    -3,  3,  0,  0, // Col 2
     1,  0,  0,  0  // Col 3
  );
  glm::mat4 MT = glm::transpose(M);

  for (const auto& patchIndices : patches) { // Faz 3 matrizes, uma para cada eixo
    glm::mat4 PX, PY, PZ;
    for (int i = 0; i < 4; ++i) {
      for (int j = 0; j < 4; ++j) {
        glm::vec3 p = controlPoints[patchIndices[i * 4 + j]];
        PX[i][j] = p.x;
        PY[i][j] = p.y;
        PZ[i][j] = p.z;
      }
    }

    // Precompute C = M * P * MT for each coordinate
    glm::mat4 CX = M * PX * MT;
    glm::mat4 CY = M * PY * MT;
    glm::mat4 CZ = M * PZ * MT;

    float step = 1.0f / tessellation;
    for (int i = 0; i < tessellation; ++i) {
      float u0 = i * step;
      float u1 = (i + 1) * step;

      for (int j = 0; j < tessellation; ++j) {
        float v0 = j * step;
        float v1 = (j + 1) * step;

        glm::vec3 pA = getBezierPoint(u0, v0, CX, CY, CZ);
        glm::vec3 pB = getBezierPoint(u0, v1, CX, CY, CZ);
        glm::vec3 pC = getBezierPoint(u1, v0, CX, CY, CZ);
        glm::vec3 pD = getBezierPoint(u1, v1, CX, CY, CZ);

        int iA = addVertex(model.vertexes, pA);
        int iB = addVertex(model.vertexes, pB);
        int iC = addVertex(model.vertexes, pC);
        int iD = addVertex(model.vertexes, pD);

        // Triangle 1: A, C, D
        model.indexes.push_back(iA);
        model.indexes.push_back(iC);
        model.indexes.push_back(iD);

        // Triangle 2: A, D, B
        model.indexes.push_back(iA);
        model.indexes.push_back(iD);
        model.indexes.push_back(iB);
      }
    }
  }

  return model;
}
