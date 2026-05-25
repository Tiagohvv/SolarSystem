#pragma once

#include <tinyxml2.h>

#include <glm/fwd.hpp>
#include <memory>
#include <vector>

#include "Model.hpp"
#include "Transformations.hpp"

#include "Frustum.hpp"

class Group {
 private:
  std::string name;
  std::vector<Group> children;
  std::vector<Model> models;
  std::vector<std::unique_ptr<Transformation>> transformations;
  glm::mat4 globalMatrix = glm::mat4(1.0f);

 public:
  Group() {};
  Group(tinyxml2::XMLElement* element);

  // Disable copying (unique_ptr is move-only)
  Group(const Group&) = delete;
  Group& operator=(const Group&) = delete;

  // Enable moving
  Group(Group&&) = default;
  Group& operator=(Group&&) = default;

  void render(float time, const Frustum& frustum, bool cullingEnabled, int& rendered, int& culled);
  void update(float time, const glm::mat4& parentMatrix);
  void addChild(Group child) { children.push_back(std::move(child)); }
  void addModel(Model model) { models.push_back(std::move(model)); }
  const std::vector<Group>& getChildren() const { return children; }
  std::vector<Group>& getChildren() { return children; }
  const std::vector<Model>& getModels() const { return models; }
  std::vector<Model>& getModels() { return models; }
  const std::string& getName() const { return name; }
  void setName(const std::string& name) { this->name = name; }
  glm::vec3 getGlobalPosition() const { return glm::vec3(globalMatrix[3]); }
  void clear();
};

Group initializeGroupFromXML(tinyxml2::XMLElement* element);
