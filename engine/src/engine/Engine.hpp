#pragma once

#include "scene/Scene.hpp"
#include "window/Camera.hpp"
#include "window/Settings.hpp"
#include "window/UI.hpp"
#include "window/Window.hpp"

class Engine {
 public:
  bool initializeEmptyScene();
  bool initializeFromFile(const std::string& filename);
  bool initialize(DisplaySettings& settings);
  void run();
  void render(float time);
  void setupProjectionAndView();
  Window* getWindow() { return &window; };
  Scene* getScene() { return &scene; };
  Camera& getCamera() { return camera; }
  static void mouseCallback(GLFWwindow* window, double xpos, double ypos);
  static void keyCallback(GLFWwindow* window, int key, int scancode, int action,
                          int mods);
  static void windowSizeUpdatedCallback(GLFWwindow* window, int width,
                                        int height);
  static void scrollCallback(GLFWwindow* window, double xoffset,
                             double yoffset);

 private:
  Window window;
  UI ui;
  Scene scene;
  Camera camera;
};
