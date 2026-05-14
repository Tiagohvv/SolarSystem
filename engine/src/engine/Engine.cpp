#include "engine/Engine.hpp"

#include <GL/gl.h>
#include <GLFW/glfw3.h>
#include <IL/il.h>
#include <tinyxml2.h>

#include <iostream>

#include "Logger.hpp"
#include "scene/Group.hpp"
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

    if (cameraProjectionElement != nullptr) {
      float fov, near, far;
      cameraProjectionElement->QueryFloatAttribute("fov", &fov);
      cameraProjectionElement->QueryFloatAttribute("near", &near);
      cameraProjectionElement->QueryFloatAttribute("far", &far);

      camera.setFov(fov);
      camera.setNear(near);
      camera.setFar(far);
    }
  }

  setupProjectionAndView();

  // Lights

  tinyxml2::XMLElement* lightsElement = root->FirstChildElement("lights");

  if (lightsElement != nullptr) {
    for (tinyxml2::XMLElement* lightElement =
             lightsElement->FirstChildElement("light");
         lightElement != nullptr;
         lightElement = lightElement->NextSiblingElement("light")) {
      std::string typeStr = lightElement->Attribute("type");

      // Read light type and store it (e.g. LightType::POINT, DIRECTIONAL, SPOTLIGHT)
      // LightType type;
      if (typeStr == "directional") {
        // type = LightType::DIRECTIONAL;
      } else if (typeStr == "point") {
        // type = LightType::POINT;
      } else if (typeStr == "spotlight" || typeStr == "spot") {
        // type = LightType::SPOTLIGHT;
      } else {
        logger.error("Unknown light type: " + typeStr);
        continue;
      }

      // Read light position if not directional
      if (typeStr != "directional") {
        float x = lightElement->FloatAttribute("posx", 0.0f);
        float y = lightElement->FloatAttribute("posy", 0.0f);
        float z = lightElement->FloatAttribute("posz", 0.0f);

        if (lightElement->Attribute("posX"))
          x = lightElement->FloatAttribute("posX");
        if (lightElement->Attribute("posY"))
          y = lightElement->FloatAttribute("posY");
        if (lightElement->Attribute("posZ"))
          z = lightElement->FloatAttribute("posZ");

        // Store position: glm::vec3(x, y, z)
      }

      // Read light direction if not point
      if (typeStr != "point") {
        float x = lightElement->FloatAttribute("dirx", 0.0f);
        float y = lightElement->FloatAttribute("diry", 0.0f);
        float z = lightElement->FloatAttribute("dirz", 0.0f);

        if (lightElement->Attribute("dirX"))
          x = lightElement->FloatAttribute("dirX");
        if (lightElement->Attribute("dirY"))
          y = lightElement->FloatAttribute("dirY");
        if (lightElement->Attribute("dirZ"))
          z = lightElement->FloatAttribute("dirZ");

        // Store direction: glm::vec3(x, y, z)
      }

      // Read cutoff if spotlight
      if (typeStr == "spotlight" || typeStr == "spot") {
        float cutoff = lightElement->FloatAttribute("cutoff", 45.0f);
        // Store cutoff: cutoff
      }

      // Add light to scene
      // scene.addLight(parsedLight);
    }
  }

  tinyxml2::XMLElement* rootGroupElement = root->FirstChildElement("group");

  if (rootGroupElement == nullptr) {
    logger.error("Failed to find root group element in file: " + filename);
    return false;
  }

  scene.setRoot(Group(rootGroupElement));

  return true;
}

bool Engine::initialize(DisplaySettings& settings) {
  if (!window.initialize(&settings, "CG Engine")) {
    std::cerr << "Failed to initialize the window." << std::endl;
    return false;
  }

  glfwSetWindowUserPointer(window.getGlfwWindow(), this);
  glfwSetFramebufferSizeCallback(window.getGlfwWindow(),
                                 windowSizeUpdatedCallback);
  glfwSetCursorPosCallback(window.getGlfwWindow(), Engine::mouseCallback);
  glfwSetScrollCallback(window.getGlfwWindow(), Engine::scrollCallback);
  glfwSetKeyCallback(window.getGlfwWindow(), Engine::keyCallback);

  setupProjectionAndView();

  ui.initialize(&window);
  
  // DevIL initialization
  ilInit();
  ilEnable(IL_ORIGIN_SET);
  ilOriginFunc(IL_ORIGIN_LOWER_LEFT);

  return true;
}

void Engine::run() {
  glEnable(GL_DEPTH_TEST);
  glEnable(GL_CULL_FACE);

  glEnable(GL_MULTISAMPLE);

  double lastTime = glfwGetTime();

  while (!glfwWindowShouldClose(window.getGlfwWindow())) {
    double currentTime = glfwGetTime();
    double deltaTime = currentTime - lastTime;
    lastTime = currentTime;

    glfwPollEvents();

    camera.update(deltaTime);

    render(static_cast<float>(currentTime));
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

void Engine::render(float time) {
  ui.render();

  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

  glLoadIdentity();

  camera.render();

  renderSceneAxis();

  scene.render(time);

  ui.postRender();
}

void Engine::mouseCallback(GLFWwindow* window, double xpos, double ypos) {
  Engine* engine = static_cast<Engine*>(glfwGetWindowUserPointer(window));
  if (!engine) return;

  engine->camera.processMouseMovement(xpos, ypos);
}

void Engine::scrollCallback(GLFWwindow* window, double xoffset,
                            double yoffset) {
  Engine* engine = static_cast<Engine*>(glfwGetWindowUserPointer(window));
  if (!engine) return;

  engine->camera.processScroll(yoffset);
}

void Engine::keyCallback(GLFWwindow* window, int key, int scancode, int action,
                         int mods) {
  Engine* engine = static_cast<Engine*>(glfwGetWindowUserPointer(window));

  if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
    glfwSetWindowShouldClose(window, true);
  }

  if (key == GLFW_KEY_C && action == GLFW_PRESS) {
    if (engine->camera.getMode() == CameraMode::STATIC) {
      engine->camera.setMode(CameraMode::ROTATE);
    } else {
      engine->camera.setMode(CameraMode::STATIC);
    }
  }
}

void Engine::windowSizeUpdatedCallback(GLFWwindow* window, int width,
                                       int height) {
  Engine* engine = static_cast<Engine*>(glfwGetWindowUserPointer(window));

  engine->getWindow()->setWindowSize(width, height);

  engine->setupProjectionAndView();
}

void Engine::setupProjectionAndView() {
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();

  float aspectRatio =
      static_cast<float>(window.width) / static_cast<float>(window.height);

  glViewport(0, 0, window.width, window.height);
  gluPerspective(camera.getFov(), aspectRatio, camera.getNear(),
                 camera.getFar());

  glMatrixMode(GL_MODELVIEW);
}
