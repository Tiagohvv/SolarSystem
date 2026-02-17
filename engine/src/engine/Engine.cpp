#include "engine/Engine.hpp"
#include <GL/gl.h>

#include <iostream>

#include "window/Settings.hpp"

bool Engine::initialize() {
  DisplaySettings settings;
  settings.width = 1920;
  settings.height = 1080;
  settings.fullscreen = false;

  if (!window.initialize(&settings, "CG Engine")) {
    std::cerr << "Failed to initialize the window." << std::endl;
    return false;
  }

  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();

  float aspectRatio =
      static_cast<float>(window.width) / static_cast<float>(window.height);

  glViewport(0, 0, window.width, window.height);
  gluPerspective(camera.getFov(), aspectRatio, camera.getNear(),
                 camera.getFar());

  glMatrixMode(GL_MODELVIEW);

  return true;
}

void Engine::run() {
  while (!glfwWindowShouldClose(window.getGlfwWindow())) {
    glfwPollEvents();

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


  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

  glLoadIdentity();

  camera.render();


  renderSceneAxis();
}
