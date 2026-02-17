#pragma once

#include "window/Camera.hpp"
#include "window/Window.hpp"

class Engine {
 public:
  bool initialize();
  void run();
  void render();

 private:
  Window window;
  Camera camera;
};
