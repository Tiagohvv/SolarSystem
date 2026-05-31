#include "Generator.hpp"

#include <vector>

#define _USE_MATH_DEFINES

#include <math.h>

#include <glm/glm.hpp>
#include <fstream>
#include <sstream>
#include <array>
#include <iostream>

glm::vec3 calcularNormal(glm::vec3 p1, glm::vec3 p2, glm::vec3 p3) {
  glm::vec3 v = p2 - p1;
  glm::vec3 w = p3 - p1;
  glm::vec3 cross = glm::cross(v, w);
  if (glm::length(cross) < 0.0001f) {
    return glm::vec3(0.0f, 1.0f, 0.0f);
  }
  return glm::normalize(cross);
}

int addVertex(std::vector<Vertex>& vertices, const Vertex& v) {
  for (size_t i = 0; i < vertices.size(); i++) {
    if (vertices[i].pos == v.pos && vertices[i].normal == v.normal && vertices[i].uv == v.uv) {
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
  glm::vec3 normal(0.0f, 1.0f, 0.0f);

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

      float u0 = (float)x / divisions;
      float v_0 = (float)z / divisions;
      float u1 = (float)(x + 1) / divisions;
      float v_1 = (float)(z + 1) / divisions;

      int indice1 = addVertex(vertices.vertexes, {v1, normal, {u0, v_0}});
      int indice2 = addVertex(vertices.vertexes, {v2, normal, {u1, v_1}});
      int indice3 = addVertex(vertices.vertexes, {v3, normal, {u1, v_0}});
      int indice4 = addVertex(vertices.vertexes, {v4, normal, {u0, v_1}});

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

      float u0 = (float)x / divisions;
      float v_0 = (float)y / divisions;
      float u1 = (float)(x + 1) / divisions;
      float v_1 = (float)(y + 1) / divisions;

      // Face frontal (+Z)
      glm::vec3 v1(x0, y0, halfSize);
      glm::vec3 v2(x1, y0, halfSize);
      glm::vec3 v3(x0, y1, halfSize);
      glm::vec3 v4(x1, y1, halfSize);
      glm::vec3 nZ_pos(0.0f, 0.0f, 1.0f);

      int indice1 = addVertex(vertices.vertexes, {v1, nZ_pos, {u0, v_0}});
      int indice2 = addVertex(vertices.vertexes, {v2, nZ_pos, {u1, v_0}});
      int indice3 = addVertex(vertices.vertexes, {v3, nZ_pos, {u0, v_1}});
      int indice4 = addVertex(vertices.vertexes, {v4, nZ_pos, {u1, v_1}});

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
      glm::vec3 nZ_neg(0.0f, 0.0f, -1.0f);

      int indice5 = addVertex(vertices.vertexes, {v5, nZ_neg, {1.0f - u0, v_0}});
      int indice6 = addVertex(vertices.vertexes, {v6, nZ_neg, {1.0f - u0, v_1}});
      int indice7 = addVertex(vertices.vertexes, {v7, nZ_neg, {1.0f - u1, v_0}});
      int indice8 = addVertex(vertices.vertexes, {v8, nZ_neg, {1.0f - u1, v_1}});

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
      glm::vec3 nY_neg(0.0f, -1.0f, 0.0f);

      int indice9 = addVertex(vertices.vertexes, {v9, nY_neg, {u0, v_1}});
      int indice10 = addVertex(vertices.vertexes, {v10, nY_neg, {u1, v_1}});
      int indice11 = addVertex(vertices.vertexes, {v11, nY_neg, {u1, v_0}});
      int indice12 = addVertex(vertices.vertexes, {v12, nY_neg, {u0, v_0}});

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
      glm::vec3 nY_pos(0.0f, 1.0f, 0.0f);

      int indice13 = addVertex(vertices.vertexes, {v13, nY_pos, {u0, 1.0f - v_1}});
      int indice14 = addVertex(vertices.vertexes, {v14, nY_pos, {u1, 1.0f - v_1}});
      int indice15 = addVertex(vertices.vertexes, {v15, nY_pos, {u0, 1.0f - v_0}});
      int indice16 = addVertex(vertices.vertexes, {v16, nY_pos, {u1, 1.0f - v_0}});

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
      glm::vec3 nX_neg(-1.0f, 0.0f, 0.0f);

      int indice17 = addVertex(vertices.vertexes, {v17, nX_neg, {u0, v_0}});
      int indice18 = addVertex(vertices.vertexes, {v18, nX_neg, {u1, v_0}});
      int indice19 = addVertex(vertices.vertexes, {v19, nX_neg, {u0, v_1}});
      int indice20 = addVertex(vertices.vertexes, {v20, nX_neg, {u1, v_1}});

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
      glm::vec3 nX_pos(1.0f, 0.0f, 0.0f);

      int indice21 = addVertex(vertices.vertexes, {v21, nX_pos, {1.0f - u0, v_0}});
      int indice22 = addVertex(vertices.vertexes, {v22, nX_pos, {1.0f - u1, v_0}});
      int indice23 = addVertex(vertices.vertexes, {v23, nX_pos, {1.0f - u0, v_1}});
      int indice24 = addVertex(vertices.vertexes, {v24, nX_pos, {1.0f - u1, v_1}});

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
    float stackAngle1 = M_PI / 2 - i * (M_PI / stacks);
    float stackAngle2 = M_PI / 2 - (i + 1) * (M_PI / stacks);

    float xy1 = radius * cos(stackAngle1);
    float z1 = radius * sin(stackAngle1);

    float xy2 = radius * cos(stackAngle2);
    float z2 = radius * sin(stackAngle2);

    for (int j = 0; j < slices; ++j) {
      float sliceAngle1 = j * (2 * M_PI / slices);
      float sliceAngle2 = (j + 1) * (2 * M_PI / slices);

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

      glm::vec3 n1 = glm::normalize(v1);
      glm::vec3 n2 = glm::normalize(v2);
      glm::vec3 n3 = glm::normalize(v3);
      glm::vec3 n4 = glm::normalize(v4);

      glm::vec2 uv1((float)j / slices, 1.0f - (float)i / stacks);
      glm::vec2 uv2((float)(j + 1) / slices, 1.0f - (float)i / stacks);
      glm::vec2 uv3((float)j / slices, 1.0f - (float)(i + 1) / stacks);
      glm::vec2 uv4((float)(j + 1) / slices, 1.0f - (float)(i + 1) / stacks);

      int indice1 = addVertex(vertices.vertexes, {v1, n1, uv1});
      int indice2 = addVertex(vertices.vertexes, {v2, n2, uv2});
      int indice3 = addVertex(vertices.vertexes, {v3, n3, uv3});
      int indice4 = addVertex(vertices.vertexes, {v4, n4, uv4});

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

Model generator::generateCone(float radius, float height, int slices, int stacks) {
  Model vertices;

  // Base do cone
  glm::vec3 nBase(0.0f, -1.0f, 0.0f);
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

    glm::vec2 uv1(0.5f, 0.5f);
    glm::vec2 uv2(0.5f + 0.5f * cos(angle1), 0.5f + 0.5f * sin(angle1));
    glm::vec2 uv3(0.5f + 0.5f * cos(angle2), 0.5f + 0.5f * sin(angle2));

    int indice1 = addVertex(vertices.vertexes, {v1, nBase, uv1});
    int indice2 = addVertex(vertices.vertexes, {v2, nBase, uv2});
    int indice3 = addVertex(vertices.vertexes, {v3, nBase, uv3});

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

      glm::vec3 n4 = glm::normalize(glm::vec3(cos(angle1) * height / radius, radius / height, sin(angle1) * height / radius));
      glm::vec3 n5 = glm::normalize(glm::vec3(cos(angle2) * height / radius, radius / height, sin(angle2) * height / radius));

      glm::vec2 uv4((float)j / slices, (float)i / stacks);
      glm::vec2 uv5((float)(j + 1) / slices, (float)i / stacks);
      glm::vec2 uv6((float)j / slices, (float)(i + 1) / stacks);
      glm::vec2 uv7((float)(j + 1) / slices, (float)(i + 1) / stacks);

      int indice4 = addVertex(vertices.vertexes, {v4, n4, uv4});
      int indice5 = addVertex(vertices.vertexes, {v5, n5, uv5});
      int indice6 = addVertex(vertices.vertexes, {v6, n4, uv6});
      int indice7 = addVertex(vertices.vertexes, {v7, n5, uv7});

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

Model generator::generateCylinder(float radius, float height, int slices, int stacks) {
  Model vertices;

  // Base do cilindro
  glm::vec3 nBase(0.0f, -1.0f, 0.0f);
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

    glm::vec2 uv1(0.75f, 0.8125f);
    glm::vec2 uv2(0.75f + 0.1875f * cos(angle1), 0.8125f + 0.1875f * sin(angle1));
    glm::vec2 uv3(0.75f + 0.1875f * cos(angle2), 0.8125f + 0.1875f * sin(angle2));

    int indice1 = addVertex(vertices.vertexes, {v1, nBase, uv1});
    int indice2 = addVertex(vertices.vertexes, {v2, nBase, uv2});
    int indice3 = addVertex(vertices.vertexes, {v3, nBase, uv3});

    vertices.indexes.push_back(indice1);
    vertices.indexes.push_back(indice2);
    vertices.indexes.push_back(indice3);
  }

  // Topo do cilindro
  glm::vec3 nTopo(0.0f, 1.0f, 0.0f);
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

    glm::vec2 uv4(0.25f, 0.8125f);
    glm::vec2 uv5(0.25f + 0.1875f * cos(angle1), 0.8125f + 0.1875f * sin(angle1));
    glm::vec2 uv6(0.25f + 0.1875f * cos(angle2), 0.8125f + 0.1875f * sin(angle2));

    int indice4 = addVertex(vertices.vertexes, {v4, nTopo, uv4});
    int indice5 = addVertex(vertices.vertexes, {v5, nTopo, uv5});
    int indice6 = addVertex(vertices.vertexes, {v6, nTopo, uv6});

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

      glm::vec3 n7(cos(angle1), 0.0f, sin(angle1));
      glm::vec3 n8(cos(angle2), 0.0f, sin(angle2));

      glm::vec2 uv7((float)j / slices, 0.625f * stackHeight1 / height);
      glm::vec2 uv8((float)(j + 1) / slices, 0.625f * stackHeight1 / height);
      glm::vec2 uv9((float)j / slices, 0.625f * stackHeight2 / height);
      glm::vec2 uv10((float)(j + 1) / slices, 0.625f * stackHeight2 / height);

      int indice7 = addVertex(vertices.vertexes, {v7, n7, uv7});
      int indice8 = addVertex(vertices.vertexes, {v8, n8, uv8});
      int indice9 = addVertex(vertices.vertexes, {v9, n7, uv9});
      int indice10 = addVertex(vertices.vertexes, {v10, n8, uv10});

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

Model generator::generateTorus(float innerRadius, float outerRadius, int slices, int stacks) {
  Model vertices;

  float tubeRadius = (outerRadius - innerRadius) / 2.0f;
  float centerRadius = (outerRadius + innerRadius) / 2.0f;

  for (int i = 0; i < stacks; ++i) {
    float stackAngle1 = i * (2 * M_PI / stacks);
    float stackAngle2 = (i + 1) * (2 * M_PI / stacks);

    for (int j = 0; j < slices; ++j) {
      float sliceAngle1 = j * (2 * M_PI / slices);
      float sliceAngle2 = (j + 1) * (2 * M_PI / slices);

      float r1 = centerRadius + tubeRadius * cos(sliceAngle1);
      float r2 = centerRadius + tubeRadius * cos(sliceAngle2);

      glm::vec3 p1(r1 * cos(stackAngle1), r1 * sin(stackAngle1), tubeRadius * sin(sliceAngle1));
      glm::vec3 p2(r1 * cos(stackAngle2), r1 * sin(stackAngle2), tubeRadius * sin(sliceAngle1));
      glm::vec3 p3(r2 * cos(stackAngle1), r2 * sin(stackAngle1), tubeRadius * sin(sliceAngle2));
      glm::vec3 p4(r2 * cos(stackAngle2), r2 * sin(stackAngle2), tubeRadius * sin(sliceAngle2));

      glm::vec3 n1 = calcularNormal(p1, p2, p3);
      glm::vec3 n2 = calcularNormal(p2, p4, p3);

      glm::vec2 uv1((float)i / stacks, (float)j / slices);
      glm::vec2 uv2((float)(i + 1) / stacks, (float)j / slices);
      glm::vec2 uv3((float)i / stacks, (float)(j + 1) / slices);
      glm::vec2 uv4((float)(i + 1) / stacks, (float)(j + 1) / slices);

      int indice1 = addVertex(vertices.vertexes, {p1, n1, uv1});
      int indice2 = addVertex(vertices.vertexes, {p2, n1, uv2});
      int indice3 = addVertex(vertices.vertexes, {p3, n1, uv3});
      int indice4 = addVertex(vertices.vertexes, {p4, n2, uv4});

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

static glm::vec3 getBezierPoint(float u, float v,
                                 const glm::mat4& CX,
                                 const glm::mat4& CY,
                                 const glm::mat4& CZ) {
  glm::vec4 U(u * u * u, u * u, u, 1.0f);
  glm::vec4 V(v * v * v, v * v, v, 1.0f);
  return glm::vec3(glm::dot(U, CX * V), glm::dot(U, CY * V),
                   glm::dot(U, CZ * V));
}

Model generator::generateBezierSurface(const std::string& patchFile, int tessellation) {
  Model model;

  if (tessellation <= 0) {
    std::cerr << "Error: Tessellation must be greater than 0." << std::endl;
    return model;
  }

  std::ifstream file(patchFile);
  if (!file.is_open()) {
    std::cerr << "Error: Could not open patch file " << patchFile << std::endl;
    return model;
  }

  int numPatches;
  file >> numPatches;

  std::vector<std::vector<int>> patches(numPatches, std::vector<int>(16));
  for (int i = 0; i < numPatches; ++i) {
    for (int j = 0; j < 16; ++j) {
      file >> patches[i][j];
      if (j < 15) {
        char comma;
        file >> comma;
      }
    }
  }

  int numControlPoints;
  file >> numControlPoints;

  std::vector<glm::vec3> controlPoints(numControlPoints);
  for (int i = 0; i < numControlPoints; ++i) {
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

  for (const auto& patchIndices : patches) {
    glm::mat4 PX, PY, PZ;
    for (int i = 0; i < 4; ++i) {
      for (int j = 0; j < 4; ++j) {
        glm::vec3 p = controlPoints[patchIndices[i * 4 + j]];
        PX[i][j] = p.x;
        PY[i][j] = p.y;
        PZ[i][j] = p.z;
      }
    }

    glm::mat4 CX = M * PX * MT;
    glm::mat4 CY = M * PY * MT;
    glm::mat4 CZ = M * PZ * MT;

    int gridSize = tessellation + 1;
    std::vector<Vertex> grid(gridSize * gridSize);
    std::vector<glm::vec3> normalSums(gridSize * gridSize, glm::vec3(0.0f));

    auto gridIndex = [gridSize](int i, int j) {
      return i * gridSize + j;
    };

    for (int i = 0; i <= tessellation; ++i) {
      for (int j = 0; j <= tessellation; ++j) {
        float u = (float)i / tessellation;
        float v = (float)j / tessellation;
        grid[gridIndex(i, j)] = {getBezierPoint(u, v, CX, CY, CZ),
                                 glm::vec3(0.0f), {u, v}};
      }
    }

    for (int i = 0; i < tessellation; ++i) {
      for (int j = 0; j < tessellation; ++j) {
        int id1 = gridIndex(i, j);
        int id2 = gridIndex(i + 1, j);
        int id3 = gridIndex(i, j + 1);
        int id4 = gridIndex(i + 1, j + 1);

        glm::vec3 n1 = calcularNormal(grid[id1].pos, grid[id2].pos, grid[id3].pos);
        glm::vec3 n2 = calcularNormal(grid[id2].pos, grid[id4].pos, grid[id3].pos);

        normalSums[id1] += n1;
        normalSums[id2] += n1 + n2;
        normalSums[id3] += n1 + n2;
        normalSums[id4] += n2;
      }
    }

    unsigned int baseIndex = model.vertexes.size();
    for (size_t i = 0; i < grid.size(); ++i) {
      if (glm::length(normalSums[i]) < 0.0001f) {
        grid[i].normal = glm::vec3(0.0f, 1.0f, 0.0f);
      } else {
        grid[i].normal = glm::normalize(normalSums[i]);
      }
      model.vertexes.push_back(grid[i]);
    }

    for (int i = 0; i < tessellation; ++i) {
      for (int j = 0; j < tessellation; ++j) {
        unsigned int id1 = baseIndex + gridIndex(i, j);
        unsigned int id2 = baseIndex + gridIndex(i + 1, j);
        unsigned int id3 = baseIndex + gridIndex(i, j + 1);
        unsigned int id4 = baseIndex + gridIndex(i + 1, j + 1);

        model.indexes.push_back(id1);
        model.indexes.push_back(id2);
        model.indexes.push_back(id3);

        model.indexes.push_back(id2);
        model.indexes.push_back(id4);
        model.indexes.push_back(id3);
      }
    }
  }

  return model;
}
