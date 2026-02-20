#pragma once

#include "scene/Group.hpp"
#include "scene/Model.hpp"
#include "scene/Scene.hpp"
#include "window/Camera.hpp"
#include "window/Settings.hpp"
#include "window/Window.hpp"

class Engine {
 public:
  bool initializeEmptyScene();
  bool initializeFromFile(const std::string& filename);
  bool initialize(DisplaySettings& settings);
  void run();
  void render();
  static void mouseCallback(GLFWwindow* window, double xpos, double ypos);

 private:
  Window window;
  Scene scene;
  Camera camera;
};
