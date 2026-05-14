#include "Model.hpp"

#include <GL/glew.h>
#include <GL/gl.h>

#include <fstream>
#include <glm/fwd.hpp>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

#include "Logger.hpp"

static debug::Logger logger;

void Model::addVertex(glm::vec3 vertex) { vertexes.push_back(vertex); }

void Model::addNormal(glm::vec3 normal) { normals.push_back(normal); }

void Model::addTexCoord(glm::vec2 texCoord) { texCoords.push_back(texCoord); }

void Model::addIndex(uint32_t index) { indexes.push_back(index); }

void Model::render() {
  if (textureID != 0) {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textureID);
  }

  glEnableClientState(GL_VERTEX_ARRAY);
  glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
  glVertexPointer(3, GL_FLOAT, 0, 0);

  if (normalsBuffer != 0 && !normals.empty()) {
    glEnableClientState(GL_NORMAL_ARRAY);
    glBindBuffer(GL_ARRAY_BUFFER, normalsBuffer);
    glNormalPointer(GL_FLOAT, 0, 0);
  }

  if (texCoordsBuffer != 0 && !texCoords.empty()) {
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    glBindBuffer(GL_ARRAY_BUFFER, texCoordsBuffer);
    glTexCoordPointer(2, GL_FLOAT, 0, 0);
  }

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer);
  glDrawElements(GL_TRIANGLES, indexes.size(), GL_UNSIGNED_INT, 0);

  if (texCoordsBuffer != 0 && !texCoords.empty()) {
    glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  }

  if (normalsBuffer != 0 && !normals.empty()) {
    glDisableClientState(GL_NORMAL_ARRAY);
  }

  glDisableClientState(GL_VERTEX_ARRAY);

  if (textureID != 0) {
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
  }
}

void Model::uploadModeltoGPU() {
  glGenBuffers(1, &vertexBuffer);
  glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
  glBufferData(GL_ARRAY_BUFFER, vertexes.size() * sizeof(glm::vec3),
               vertexes.data(), GL_STATIC_DRAW);

  if (!normals.empty()) {
    glGenBuffers(1, &normalsBuffer);
    glBindBuffer(GL_ARRAY_BUFFER, normalsBuffer);
    glBufferData(GL_ARRAY_BUFFER, normals.size() * sizeof(glm::vec3),
                 normals.data(), GL_STATIC_DRAW);
  }

  if (!texCoords.empty()) {
    glGenBuffers(1, &texCoordsBuffer);
    glBindBuffer(GL_ARRAY_BUFFER, texCoordsBuffer);
    glBufferData(GL_ARRAY_BUFFER, texCoords.size() * sizeof(glm::vec2),
                 texCoords.data(), GL_STATIC_DRAW);
  }

  glGenBuffers(1, &indexBuffer);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, indexes.size() * sizeof(uint32_t),
               indexes.data(), GL_STATIC_DRAW);
}

size_t parseFirstIndex(std::string_view string) {
  if (const size_t pos = string.find('/'); pos != std::string::npos) {
    return std::stoi(std::string(string.substr(0, pos)));
  }
  return std::stoi(std::string(string));
}

std::optional<Model> loadModel(const std::string& name,
                               const std::string& filename) {
  Model model;

  std::ifstream file(filename);
  if (!file.is_open()) {
    logger.error("Failed to open file: " + filename);
    return {};
  }

  std::string line;
  while (std::getline(file, line)) {
    std::istringstream iss(line);
    std::string type;
    iss >> type;

    if (type == "v") {
      glm::vec3 vertex;
      iss >> vertex.x >> vertex.y >> vertex.z;
      model.addVertex(vertex);
    } else if (type == "f") {
      uint32_t index;
      std::string vertex1, vertex2, vertex3;
      iss >> vertex1 >> vertex2 >> vertex3;

      size_t i1 = parseFirstIndex(vertex1) - 1;
      size_t i2 = parseFirstIndex(vertex2) - 1;
      size_t i3 = parseFirstIndex(vertex3) - 1;

      model.addIndex(i1);
      model.addIndex(i2);
      model.addIndex(i3);
    }
  }

  model.setName(name);

  file.close();
  return model;
}
