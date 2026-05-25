#pragma once

#include <GL/glew.h>
#define GLFW_INCLUDE_GLU
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <string>

#include "scene/Group.hpp"

enum class CameraMode { STATIC, ROTATE };

class Camera {
 private:
  float fov = 60.0f;
  float near = 1.0f;
  float far = 1000.0f;
  glm::vec3 position = glm::vec3(30.0f, -20.0f, 10.0f);
  glm::vec3 lookingAt = glm::vec3(0.0f, 0.0f, 0.0f);
  glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
  CameraMode mode = CameraMode::STATIC;
  float turntableRadius = 5.0f;
  float yaw = -90.0f;
  float pitch = 0.0f;
  float sensitivity = 0.1f;
  bool firstMouse = true;
  double lastX, lastY;
  Group* followingGroup = nullptr;
  glm::vec3 relativeOffset = glm::vec3(0.0f);
  float zoomScale = 1.0f;

public:
  Camera(float fov = 45.0f, float near = 0.001f, float far = 2000.0f,
         glm::vec3 position = glm::vec3(8.0f, 8.0f, 8.0f),
         glm::vec3 lookingAt = glm::vec3(0.0f, 0.0f, 0.0f),
         glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f))
      : fov(fov),
        near(near),
        far(far),
        position(position),
        lookingAt(lookingAt),
        up(up) {}
  void setPosition(glm::vec3 position);
  void setLookingAt(glm::vec3 lookingAt);
  void setUp(glm::vec3 up);
  void setFov(float fov);
  void setNear(float near);
  void setFar(float far);
  void render();
  float getFov() { return fov; }
  float getNear() { return near; }
  float getFar() { return far; }
  glm::vec3 getPosition() { return position; }
  glm::vec3 getLookingAt() { return lookingAt; }
  glm::vec3 getUp() { return up; }
  void processMouseMovement(double xpos, double ypos);
  void processScroll(double yoffset);
  void update(double deltaTime);
  void setMode(CameraMode newMode);
  CameraMode getMode() { return mode; }
  void setFollowingGroup(Group* group);
  Group* getFollowingGroup() { return followingGroup; }
  float getTurntableRadius() const { return turntableRadius; }
  void setTurntableRadius(float r);
  float getZoomScale() const { return zoomScale; }
  void setZoomScale(float scale);

 private:
  void updateView();
  void syncInternalState();
};
