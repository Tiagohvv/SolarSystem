#pragma once

#include "Group.hpp"

struct Scene {
 private:
  Group root;

 public:
  void render(float time);
  void setRoot(Group root) { this->root = std::move(root); }
  Group* getRoot() { return &root; }
  void clear();
};
