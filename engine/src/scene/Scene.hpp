#pragma once

#include "Group.hpp"

struct Scene {
 private:
  Group root;

 public:
  void render();
  void setRoot(Group root) { this->root = root; }
  Group* getRoot() { return &root; }
  void clear();
};
