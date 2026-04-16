#pragma once

#include <tinyxml2.h>

#include <glm/fwd.hpp>
#include <memory>
#include <vector>

#include "Model.hpp"
#include "Transformations.hpp"

class Group {
 private:
  std::vector<Group> children;
  std::vector<Model> models;
  std::vector<std::unique_ptr<Transformation>> transformations;

 public:
  Group() {};
  Group(tinyxml2::XMLElement* element);

  // Disable copying (unique_ptr is move-only)
  Group(const Group&) = delete;
  Group& operator=(const Group&) = delete;

  // Enable moving
  Group(Group&&) = default;
  Group& operator=(Group&&) = default;

  void render(float time);
  void addChild(Group child) { children.push_back(std::move(child)); }
  void addModel(Model model) { models.push_back(std::move(model)); }
  const std::vector<Group>& getChildren() const { return children; }
  const std::vector<Model>& getModels() const { return models; }
  void clear();
};

Group initializeGroupFromXML(tinyxml2::XMLElement* element);
