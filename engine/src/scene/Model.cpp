#include "Model.hpp"

#include <GL/gl.h>

#include <fstream>
#include <glm/fwd.hpp>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>

#include "Logger.hpp"

static debug::Logger logger;

void Model::addVertex(glm::vec3 vertex) { vertices.push_back(vertex); }

void Model::render() {
  glBegin(GL_TRIANGLES);

  for (const glm::vec3& vertex : vertices) {
    glVertex3f(vertex.x, vertex.y, vertex.z);
  }

  glEnd();
}

std::optional<Model> loadModel(const std::string& filename) {
  Model model;

  // Load model from file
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
      // std::cout << "Loaded vertex: " << vertex.x << ", " << vertex.y << ", "
      // << vertex.z << std::endl;
      model.addVertex(vertex);
    }
  }

  model.setName(filename);

  file.close();

  return model;
}

size_t parseFirstIndex(std::string_view string) {
  if (const size_t pos = string.find('/'); pos != std::string::npos) {
    return std::stoi(std::string(string.substr(0, pos)));
  }
  return std::stoi(std::string(string));
}

std::optional<Model> loadModelFromObj(const std::string& filename) {
  std::vector<glm::vec3> vertices;
  std::vector<glm::ivec3> faces;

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
      vertices.push_back(vertex);
    } else if (type == "f") {
      std::string vertex1, vertex2, vertex3;
      iss >> vertex1 >> vertex2 >> vertex3;

      size_t i1 = parseFirstIndex(vertex1) - 1;
      size_t i2 = parseFirstIndex(vertex2) - 1;
      size_t i3 = parseFirstIndex(vertex3) - 1;

      faces.push_back(glm::ivec3(i1, i2, i3));
    }
  }

  Model model;
  
  for (const glm::ivec3& face : faces) {
    model.addVertex(vertices[face.x]);
    model.addVertex(vertices[face.y]);
    model.addVertex(vertices[face.z]);
  }

  model.setName(filename);

  file.close();
  return model;
}
