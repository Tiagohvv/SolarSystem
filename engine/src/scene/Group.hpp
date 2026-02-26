#pragma once

#include <tinyxml2.h>

#include <vector>

#include "Model.hpp"

class Group {
 private:
  std::vector<Group> children;
  std::vector<Model> models;

 public:
  Group() {};
  Group(tinyxml2::XMLElement* element);
  void render();
  void addChild(Group child) { children.push_back(child); }
  void addModel(Model model) { models.push_back(model); }
  void clear();
};

Group initializeGroupFromXML(tinyxml2::XMLElement* element);
