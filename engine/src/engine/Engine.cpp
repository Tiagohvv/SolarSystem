#include "engine/Engine.hpp"

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <IL/il.h>
#include <tinyxml2.h>

#include <algorithm>
#include <iostream>

#include "Logger.hpp"
#include "scene/Group.hpp"
#include "scene/Frustum.hpp"
#include "window/Settings.hpp"
#include <glm/gtc/type_ptr.hpp>

static debug::Logger logger;

namespace {
float getFloatAttribute(tinyxml2::XMLElement* element, const char* upperName,
                        const char* lowerName, float defaultValue = 0.0f) {
  if (element->FindAttribute(upperName) != nullptr) {
    return element->FloatAttribute(upperName, defaultValue);
  }

  return element->FloatAttribute(lowerName, defaultValue);
}
}  // namespace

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

  lights.clear();
  if (lightsElement != nullptr) {
    for (tinyxml2::XMLElement* lightElement =
             lightsElement->FirstChildElement("light");
         lightElement != nullptr;
         lightElement = lightElement->NextSiblingElement("light")) {
      const char* type = lightElement->Attribute("type");
      if (type == nullptr) {
        logger.error("Light is missing type attribute.");
        return false;
      }

      std::string typeStr = type;
      Light light;
      if (typeStr == "directional") {
        light.type = LightType::Directional;
        light.direction = glm::vec3(
            getFloatAttribute(lightElement, "dirX", "dirx"),
            getFloatAttribute(lightElement, "dirY", "diry"),
            getFloatAttribute(lightElement, "dirZ", "dirz"));
      } else if (typeStr == "point") {
        light.type = LightType::Point;
        light.position = glm::vec3(
            getFloatAttribute(lightElement, "posX", "posx"),
            getFloatAttribute(lightElement, "posY", "posy"),
            getFloatAttribute(lightElement, "posZ", "posz"));
      } else if (typeStr == "spot" || typeStr == "spotlight") {
        light.type = LightType::Spotlight;
        light.position = glm::vec3(
            getFloatAttribute(lightElement, "posX", "posx"),
            getFloatAttribute(lightElement, "posY", "posy"),
            getFloatAttribute(lightElement, "posZ", "posz"));
        light.direction = glm::vec3(
            getFloatAttribute(lightElement, "dirX", "dirx"),
            getFloatAttribute(lightElement, "dirY", "diry"),
            getFloatAttribute(lightElement, "dirZ", "dirz"));
        light.cutoff = lightElement->FloatAttribute("cutoff", 45.0f);
      } else {
        logger.error("Unknown light type: " + typeStr);
        return false;
      }

      lights.push_back(light);
    }
  }
  setupWorldLights();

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

  float ambientLight[4] = {1.0f, 1.0f, 1.0f, 1.0f};
  glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambientLight);
  
  // DevIL initialization
  ilInit();
  ilEnable(IL_ORIGIN_SET);
  ilOriginFunc(IL_ORIGIN_LOWER_LEFT);

  return true;
}

void Engine::setupWorldLights() {
  for (int i = 0; i < 8; ++i) {
    glLightf(GL_LIGHT0 + i, GL_SPOT_CUTOFF, 180.0f);
    glDisable(GL_LIGHT0 + i);
  }

  const size_t lightCount = std::min(lights.size(), static_cast<size_t>(8));
  for (size_t i = 0; i < lightCount; ++i) {
    const GLenum lightEnum = GL_LIGHT0 + static_cast<GLenum>(i);
    constexpr float white[4] = {1.0f, 1.0f, 1.0f, 1.0f};

    glEnable(lightEnum);
    glLightfv(lightEnum, GL_DIFFUSE, white);
    glLightfv(lightEnum, GL_SPECULAR, white);
  }
}

void Engine::addLight(Light light) {
  lights.push_back(light);
  setupWorldLights();
}

void Engine::removeLight(size_t index) {
  if (index >= lights.size()) return;

  lights.erase(lights.begin() + index);
  setupWorldLights();
}

void Engine::refreshLights() {
  setupWorldLights();
}

void Engine::renderLights() {
  const size_t lightCount = std::min(lights.size(), static_cast<size_t>(8));
  for (size_t i = 0; i < lightCount; ++i) {
    const GLenum lightEnum = GL_LIGHT0 + static_cast<GLenum>(i);
    const Light& light = lights[i];

    if (light.type == LightType::Directional) {
      const float direction[4] = {
          light.direction.x, light.direction.y, light.direction.z, 0.0f};
      glLightfv(lightEnum, GL_POSITION, direction);
      glLightf(lightEnum, GL_SPOT_CUTOFF, 180.0f);
    } else if (light.type == LightType::Point) {
      const float position[4] = {
          light.position.x, light.position.y, light.position.z, 1.0f};
      glLightfv(lightEnum, GL_POSITION, position);
      glLightf(lightEnum, GL_SPOT_CUTOFF, 180.0f);
    } else if (light.type == LightType::Spotlight) {
      const float position[4] = {
          light.position.x, light.position.y, light.position.z, 1.0f};
      const float direction[3] = {
          light.direction.x, light.direction.y, light.direction.z};

      glLightfv(lightEnum, GL_POSITION, position);
      glLightfv(lightEnum, GL_SPOT_DIRECTION, direction);
      glLightf(lightEnum, GL_SPOT_CUTOFF, light.cutoff);
    }
  }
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

    scene.update(static_cast<float>(currentTime));
    if (!auxFrustumCamEnabled) {
      camera.update(deltaTime);
    }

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

void drawFrustumWireframe(const glm::vec3 corners[8]) {
  GLboolean lighting = glIsEnabled(GL_LIGHTING);
  GLboolean texture = glIsEnabled(GL_TEXTURE_2D);
  glDisable(GL_LIGHTING);
  glDisable(GL_TEXTURE_2D);

  glLineWidth(2.5f);
  glColor3f(1.0f, 1.0f, 0.0f); // Bright yellow

  glBegin(GL_LINES);
  // Near plane (ntl -> ntr -> nbr -> nbl -> ntl)
  for (int i = 0; i < 4; ++i) {
    glVertex3fv(&corners[i][0]);
    glVertex3fv(&corners[(i + 1) % 4][0]);
  }
  // Far plane (ftl -> ftr -> fbr -> fbl -> ftl)
  for (int i = 0; i < 4; ++i) {
    glVertex3fv(&corners[4 + i][0]);
    glVertex3fv(&corners[4 + (i + 1) % 4][0]);
  }
  // Connectors (ntl->ftl, ntr->ftr, nbr->fbr, nbl->fbl)
  for (int i = 0; i < 4; ++i) {
    glVertex3fv(&corners[i][0]);
    glVertex3fv(&corners[4 + i][0]);
  }
  glEnd();

  glLineWidth(1.0f);
  glColor3f(1.0f, 1.0f, 1.0f);

  if (lighting) glEnable(GL_LIGHTING);
  if (texture) glEnable(GL_TEXTURE_2D);
}

void Engine::render(float time) {
  setupProjectionAndView();

  ui.render();

  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  glEnable(GL_TEXTURE_2D);
  glEnable(GL_LIGHTING);
  glEnable(GL_RESCALE_NORMAL);

  glLoadIdentity();

  if (auxFrustumCamEnabled) {
    glm::vec3 viewDir = glm::normalize(origCamLook - origCamPos);
    glm::vec3 eye = origCamPos + auxCamDistance * origCamUp;
    gluLookAt(eye.x, eye.y, eye.z, origCamPos.x, origCamPos.y, origCamPos.z, viewDir.x, viewDir.y, viewDir.z);
  } else {
    camera.render();
  }

  renderLights();
  renderSceneAxis();

  // If auxiliary camera is disabled, continuously save active camera properties
  if (!auxFrustumCamEnabled) {
    origCamPos = camera.getPosition();
    origCamLook = camera.getLookingAt();
    origCamUp = camera.getUp();
    origCamFov = camera.getFov();
    origCamNear = camera.getNear();
    origCamFar = camera.getFar();
    origCamAspect = static_cast<float>(window.width) / static_cast<float>(window.height);
  }

  Frustum frustum;
  frustum.extractGeometrically(origCamPos, origCamLook, origCamUp, origCamFov, origCamAspect, origCamNear, origCamFar);

  modelsRendered = 0;
  modelsCulled = 0;

  scene.render(time, frustum, frustumCullingEnabled, modelsRendered, modelsCulled);

  if (auxFrustumCamEnabled) {
    drawFrustumWireframe(frustum.corners);
  }

  ui.postRender();
}

void Engine::mouseCallback(GLFWwindow* window, double xpos, double ypos) {
  Engine* engine = static_cast<Engine*>(glfwGetWindowUserPointer(window));
  if (!engine || engine->isAuxFrustumCamEnabled()) return;

  engine->camera.processMouseMovement(xpos, ypos);
}

void Engine::scrollCallback(GLFWwindow* window, double xoffset,
                            double yoffset) {
  Engine* engine = static_cast<Engine*>(glfwGetWindowUserPointer(window));
  if (!engine || engine->isAuxFrustumCamEnabled()) return;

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
  float farPlane = camera.getFar();
  if (auxFrustumCamEnabled) {
    farPlane *= 3.0f;
  }
  gluPerspective(camera.getFov(), aspectRatio, camera.getNear(), farPlane);

  glMatrixMode(GL_MODELVIEW);
}

void Engine::setAuxFrustumCamEnabled(bool enabled) {
  auxFrustumCamEnabled = enabled;
}
