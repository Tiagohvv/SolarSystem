#pragma once

#include <glm/glm.hpp>
#include <optional>
#include <string>
#include <vector>

class Model {
 private:
  std::string name;
  std::vector<glm::vec3> vertexes;
  std::vector<glm::vec3> normals;
  std::vector<glm::vec2> texCoords;
  std::vector<uint32_t> indexes;
  
  uint32_t vertexBuffer;
  uint32_t normalsBuffer;
  uint32_t texCoordsBuffer;
  uint32_t indexBuffer;
  
  uint32_t textureID = 0;

 public:
  Model() : vertexBuffer(0), normalsBuffer(0), texCoordsBuffer(0), indexBuffer(0) {};
  void addVertex(glm::vec3 vertex);
  void addNormal(glm::vec3 normal);
  void addTexCoord(glm::vec2 texCoord);
  void addIndex(uint32_t index);
  
  void setTexture(uint32_t texID) { this->textureID = texID; }
  void setName(const std::string& name) { this->name = name; }
  const std::string& getName() const { return name; }
  void render();
  void uploadModeltoGPU();
  size_t getVertexCount() { return vertexes.size(); }
};

std::optional<Model> loadModel(const std::string& name,
                               const std::string& filename);
