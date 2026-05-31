#pragma once

#include "scene/Light.hpp"
#include "scene/Scene.hpp"
#include "window/Camera.hpp"
#include "window/Settings.hpp"
#include "window/UI.hpp"
#include "window/Window.hpp"

#include <vector>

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

  bool isFrustumCullingEnabled() const { return frustumCullingEnabled; }
  void setFrustumCullingEnabled(bool enabled) { frustumCullingEnabled = enabled; }
  int getModelsRendered() const { return modelsRendered; }
  int getModelsCulled() const { return modelsCulled; }
  bool isAuxFrustumCamEnabled() const { return auxFrustumCamEnabled; }
  void setAuxFrustumCamEnabled(bool enabled);
  float getAuxCamDistance() const { return auxCamDistance; }
  void setAuxCamDistance(float dist) { auxCamDistance = dist; }
  std::vector<Light>& getLights() { return lights; }
  void addLight(Light light);
  void removeLight(size_t index);
  void refreshLights();

 private:
  Window window;
  UI ui;
  Scene scene;
  Camera camera;
  std::vector<Light> lights;
  bool frustumCullingEnabled = true;
  int modelsRendered = 0;
  int modelsCulled = 0;
  bool auxFrustumCamEnabled = false;
  float auxCamDistance = 100.0f;

  // Stored original camera parameters for frustum debug
  glm::vec3 origCamPos = glm::vec3(0.0f);
  glm::vec3 origCamLook = glm::vec3(0.0f);
  glm::vec3 origCamUp = glm::vec3(0.0f, 1.0f, 0.0f);
  float origCamFov = 60.0f;
  float origCamNear = 1.0f;
  float origCamFar = 1000.0f;
  float origCamAspect = 1.0f;

  void setupWorldLights();
  void renderLights();
};
