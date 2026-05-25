#pragma once

#include "Group.hpp"

struct Scene {
 private:
  Group root;

 public:
  void render(float time, const Frustum& frustum, bool cullingEnabled, int& rendered, int& culled);
  void update(float time);
  void setRoot(Group root) { this->root = std::move(root); }
  Group* getRoot() { return &root; }
  void findNamedGroups(std::vector<Group*>& namedGroups);
  void clear();
};
