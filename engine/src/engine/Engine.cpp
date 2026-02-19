#include "engine/Engine.hpp"

#include <GL/gl.h>
#include <GLFW/glfw3.h>

#include <iostream>

#include "scene/Model.hpp"
#include "window/Settings.hpp"

bool Engine::initialize() {
  DisplaySettings settings;
  settings.width = 1280;
  settings.height = 720;
  settings.fullscreen = true;

  if (!window.initialize(&settings, "CG Engine")) {
    std::cerr << "Failed to initialize the window." << std::endl;
    return false;
  }

  glfwSetWindowUserPointer(window.getGlfwWindow(), this);
  glfwSetCursorPosCallback(window.getGlfwWindow(), Engine::mouseCallback);

  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();

  float aspectRatio =
      static_cast<float>(window.width) / static_cast<float>(window.height);

  glViewport(0, 0, window.width, window.height);
  gluPerspective(camera.getFov(), aspectRatio, camera.getNear(),
                 camera.getFar());

  glMatrixMode(GL_MODELVIEW);

  std::optional<Model> loadedModel = loadModel("assets/models/sphere.3d");

  if (loadedModel.has_value()) {
    model = loadedModel.value();
  } else {
    std::cerr << "Failed to load model." << std::endl;
    return false;
  }

  return true;
}

void Engine::run() {

  double lastTime = glfwGetTime();

  while (!glfwWindowShouldClose(window.getGlfwWindow())) {
    double currentTime = glfwGetTime();
    double deltaTime = currentTime - lastTime;
    lastTime = currentTime;

    glfwPollEvents();

    camera.update(deltaTime);

    render();
    glfwSwapBuffers(window.getGlfwWindow());
  }

  Window::terminate();
}

void renderSceneAxis() {
  glBegin(GL_LINES);

  // x-axis
  glColor3f(1.0, 0.0, 0.0);
  glVertex3f(-1000.0, 0.0, 0.0);
  glVertex3f(1000.0, 0.0, 0.0);

  // y-axis
  glColor3f(0.0, 1.0, 0.0);
  glVertex3f(0.0, -1000.0, 0.0);
  glVertex3f(0.0, 1000.0, 0.0);

  // z-axis
  glColor3f(0.0, 0.0, 1.0);
  glVertex3f(0.0, 0.0, -1000.0);
  glVertex3f(0.0, 0.0, 1000.0);

  glColor3f(1.0, 1.0, 1.0);

  glEnd();
}

void Engine::render() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

  glLoadIdentity();

  camera.render();
  model.render();

  renderSceneAxis();
}

void Engine::mouseCallback(GLFWwindow* window, double xpos, double ypos) {
  Engine* engine = static_cast<Engine*>(glfwGetWindowUserPointer(window));
  if (!engine) return;

  engine->camera.processMouseMovement(xpos, ypos);
}
