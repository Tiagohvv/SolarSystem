#pragma once

#include <tinyxml2.h>

#include <glm/fwd.hpp>
#include <vector>

#include "Model.hpp"

enum class Transformation { TRANSLATE, SCALE, ROTATE };

class Group {
 private:
  std::vector<Group> children;
  std::vector<Model> models;
  glm::vec3 translation = glm::vec3(0.0f, 0.0f, 0.0f);
  glm::vec3 scale = glm::vec3(1.0f, 1.0f, 1.0f);
  glm::vec3 rotation = glm::vec3(0.0f, 0.0f, 0.0f);
  float rotationAngle = 0.0f;
  void applyTranslation();
  std::vector<Transformation> transformationOrder;

 public:
  Group() {};
  Group(tinyxml2::XMLElement* element);
  void render();
  void addChild(Group child) { children.push_back(child); }
  void addModel(Model model) { models.push_back(model); }
  const std::vector<Group>& getChildren() const { return children; }
  const std::vector<Model>& getModels() const { return models; }
  void clear();
};

Group initializeGroupFromXML(tinyxml2::XMLElement* element);
