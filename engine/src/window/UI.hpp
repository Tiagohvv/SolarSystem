#pragma once

#include <GLFW/glfw3.h>
#include <imgui.h>

#include "../window/Window.hpp"

class UI {
 private:
  Window* window;
  float fps = 0.0f;
  ImGuiIO* io = nullptr;
  double lastFpsUpdate = 0.0; 

 public:
  void initialize(Window* window);
  void render();
  void postRender();
  void shutdown();
  void setFPS(float fps) { this->fps = fps; }
};
