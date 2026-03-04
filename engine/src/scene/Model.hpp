#pragma once

#include <glm/glm.hpp>
#include <optional>
#include <string>
#include <vector>

class Model {
 private:
  std::string name;
  std::vector<glm::vec3> vertices;

 public:
  Model() {};
  void addVertex(glm::vec3 vertex);
  void setName(const std::string& name) { this->name = name; }
  void render();
};

std::optional<Model> loadModel(const std::string& filename);
std::optional<Model> loadModelFromObj(const std::string& filename);
