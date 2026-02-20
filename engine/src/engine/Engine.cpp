#include "engine/Engine.hpp"

#include <GL/gl.h>
#include <GLFW/glfw3.h>
#include <tinyxml2.h>

#include <iostream>

#include "Logger.hpp"
#include "scene/Group.hpp"
#include "scene/Model.hpp"
#include "window/Settings.hpp"

static debug::Logger logger;

bool Engine::initializeEmptyScene() {
  DisplaySettings settings;
  settings.width = 1280;
  settings.height = 720;
  settings.fullscreen = true;

  if (!Engine::initialize(settings)) {
    logger.error("Failed to initialize empty scene.");
    return false;
  };

  std::optional<Model> loadedModel = loadModel("assets/models/sphere-tiago.3d");

  if (loadedModel.has_value()) {
    model = loadedModel.value();
  } else {
    std::cerr << "Failed to load model." << std::endl;
    return false;
  }

  return true;
}

bool Engine::initializeFromFile(const std::string& filename) {
  tinyxml2::XMLDocument doc;

  if (doc.LoadFile(filename.c_str()) != tinyxml2::XML_SUCCESS) {
    logger.error("Failed to load file: " + filename);
    return false;
  }

  tinyxml2::XMLElement* root = doc.FirstChildElement("world");

  if (root == nullptr) {
    logger.error("Failed to find root element in file: " + filename);
    return false;
  }

  // Window

  tinyxml2::XMLElement* windowElement = root->FirstChildElement("window");

  if (windowElement == nullptr) {
    logger.error("Failed to find window element in file: " + filename);
    return false;
  }

  DisplaySettings settings;
  windowElement->QueryIntAttribute("width", &settings.width);
  windowElement->QueryIntAttribute("height", &settings.height);
  settings.fullscreen = false;

  if (!Engine::initialize(settings)) {
    logger.error("Failed to initialize scene from file: " + filename + ".");
    return false;
  };

  // Camera

  tinyxml2::XMLElement* cameraElement = root->FirstChildElement("camera");

  if (cameraElement != nullptr) {
    // Camera settings
    tinyxml2::XMLElement* cameraPositionElement =
        cameraElement->FirstChildElement("position");
    tinyxml2::XMLElement* cameraLookingAtElement =
        cameraElement->FirstChildElement("lookAt");
    tinyxml2::XMLElement* cameraUpElement =
        cameraElement->FirstChildElement("up");
    tinyxml2::XMLElement* cameraProjectionElement =
        cameraElement->FirstChildElement("projection");

    if (cameraPositionElement != nullptr) {
      float x, y, z;
      cameraPositionElement->QueryFloatAttribute("x", &x);
      cameraPositionElement->QueryFloatAttribute("y", &y);
      cameraPositionElement->QueryFloatAttribute("z", &z);

      camera.setPosition(glm::vec3(x, y, z));
    }

    if (cameraLookingAtElement != nullptr) {
      float x, y, z;
      cameraLookingAtElement->QueryFloatAttribute("x", &x);
      cameraLookingAtElement->QueryFloatAttribute("y", &y);
      cameraLookingAtElement->QueryFloatAttribute("z", &z);

      camera.setLookingAt(glm::vec3(x, y, z));
    }

    if (cameraUpElement != nullptr) {
      float x, y, z;
      cameraUpElement->QueryFloatAttribute("x", &x);
      cameraUpElement->QueryFloatAttribute("y", &y);
      cameraUpElement->QueryFloatAttribute("z", &z);

      camera.setUp(glm::vec3(x, y, z));
    }
  }

  tinyxml2::XMLElement* rootGroupElement = root->FirstChildElement("group");

  if (rootGroupElement == nullptr) {
    logger.error("Failed to find root group element in file: " + filename);
    return false;
  }

  group = Group(rootGroupElement);

  return true;
}

bool Engine::initialize(DisplaySettings& settings) {
  if (!window.initialize(&settings, "CG Engine")) {
    std::cerr << "Failed to initialize the window." << std::endl;
    return false;
  }

  glfwSetWindowUserPointer(window.getGlfwWindow(), this);
  glfwSetCursorPosCallback(window.getGlfwWindow(), Engine::mouseCallback);
  glfwSetInputMode(window.getGlfwWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);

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
  // glEnable(GL_DEPTH_TEST);
  glEnable(GL_CULL_FACE);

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
  group.render();
  model.render();

  renderSceneAxis();
}

void Engine::mouseCallback(GLFWwindow* window, double xpos, double ypos) {
  Engine* engine = static_cast<Engine*>(glfwGetWindowUserPointer(window));
  if (!engine) return;

  engine->camera.processMouseMovement(xpos, ypos);
}

// void Engine::scrollCallback(GLFWwindow* window, double xoffset, double
// yoffset) {
//   Engine* engine = static_cast<Engine*>(glfwGetWindowUserPointer(window));
//   if (!engine) return;

//   // Implement zoom functionality based on scroll input
// }
