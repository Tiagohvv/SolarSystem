#pragma once

#include "scene/Model.hpp"
#include "window/Camera.hpp"
#include "window/Window.hpp"

class Engine {
 public:
  bool initialize();
  void run();
  void render();
  static void mouseCallback(GLFWwindow* window, double xpos, double ypos);

 private:
  Window window;
  Model model;
  Camera camera;
};
