#pragma once

#include <glm/glm.hpp>
#include <optional>
#include <string>
#include <vector>

class Model {
 private:
  std::string name;
  std::vector<glm::vec3> vertexes;
  std::vector<uint32_t> indexes;
  uint32_t vertexBuffer;
  uint32_t indexBuffer; 
 
  

 public:
  Model() {};
  void addVertex(glm::vec3 vertex);
  void addIndex(uint32_t index);
  void setName(const std::string& name) { this->name = name; }
  void render();
  void uploadModeltoGPU();
  size_t getVertexCount() { return vertexes.size(); }
};

std::optional<Model> loadModel(const std::string& filename);
std::optional<Model> loadModelFromObj(const std::string& filename);
