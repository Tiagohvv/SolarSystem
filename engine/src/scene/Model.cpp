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

void Model::addVertex(glm::vec3 vertex) {
    vertices.push_back(vertex);
}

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
      std::cout << "Loaded vertex: " << vertex.x << ", " << vertex.y << ", " << vertex.z << std::endl;
      model.addVertex(vertex);
    }
  }

  model.setName(filename);

  file.close();

  return model;
}
