#pragma once

#include <glm/glm.hpp>
#include <optional>
#include <string>
#include <vector>

struct Material {
  glm::vec4 diffuse = glm::vec4(0.8f, 0.8f, 0.8f, 1.0f);
  glm::vec4 ambient = glm::vec4(0.2f, 0.2f, 0.2f, 1.0f);
  glm::vec4 specular = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
  glm::vec4 emissive = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
  float shininess = 0.0f;
};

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
  Material material;
  bool isTransparent = false;
  glm::vec3 minBound = glm::vec3(0.0f);
  glm::vec3 maxBound = glm::vec3(0.0f);
  void calculateAABB();

 public:
  Model() : vertexBuffer(0), normalsBuffer(0), texCoordsBuffer(0), indexBuffer(0) {};
  void addVertex(glm::vec3 vertex);
  void addNormal(glm::vec3 normal);
  void addTexCoord(glm::vec2 texCoord);
  void addIndex(uint32_t index);
  
  void setTexture(uint32_t texID) { this->textureID = texID; }
  void setMaterial(const Material& mat) { this->material = mat; }
  const Material& getMaterial() const { return material; }
  void setTransparent(bool t) { this->isTransparent = t; }

  void setName(const std::string& name) { this->name = name; }
  const std::string& getName() const { return name; }
  void render();
  void uploadModeltoGPU();
  size_t getVertexCount() { return vertexes.size(); }
  glm::vec3 getMinBound() const { return minBound; }
  glm::vec3 getMaxBound() const { return maxBound; }
};

std::optional<Model> loadModel(const std::string& name,
                               const std::string& filename);
