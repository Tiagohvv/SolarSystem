#include "Camera.hpp"

void Camera::render() {
  gluLookAt(position.x, position.y, position.z, lookingAt.x, lookingAt.y,
            lookingAt.z, up.x, up.y, up.z);
}

void Camera::setPosition(glm::vec3 position) {
  this->position = position;
  syncInternalState();
}

void Camera::setLookingAt(glm::vec3 lookingAt) {
  this->lookingAt = lookingAt;
  syncInternalState();
}

void Camera::setUp(glm::vec3 up) { this->up = up; }

void Camera::setFov(float fov) { this->fov = fov; }

void Camera::setNear(float near) { this->near = near; }

void Camera::setFar(float far) { this->far = far; }

void Camera::updateView() {
  if (mode == CameraMode::ROTATE) {
    float yawR = glm::radians(yaw);
    float pitchR = glm::radians(pitch);
    position = lookingAt + turntableRadius *
                               glm::vec3(cos(pitchR) * cos(yawR),
                                         sin(pitchR),
                                         cos(pitchR) * sin(yawR));
  } else {
    position = lookingAt + relativeOffset;
  }
}

void Camera::syncInternalState() {
  glm::vec3 offset = position - lookingAt;
  turntableRadius = glm::length(offset);

  if (turntableRadius > 0.001f) {
    pitch = glm::degrees(asin(offset.y / turntableRadius));
    yaw = glm::degrees(atan2(offset.z, offset.x));
  }

  relativeOffset = offset;
}

void Camera::processMouseMovement(double xpos, double ypos) {
  if (firstMouse) {
    lastX = xpos;
    lastY = ypos;
    firstMouse = false;
  }

  float xOffset = static_cast<float>(xpos - lastX) * sensitivity;
  float yOffset = static_cast<float>(lastY - ypos) * sensitivity;
  lastX = xpos;
  lastY = ypos;

  yaw += xOffset;
  pitch += yOffset;

  if (pitch > 89.0f) pitch = 89.0f;
  if (pitch < -89.0f) pitch = -89.0f;

  updateView();
}

void Camera::processScroll(double yoffset) {
  if (mode == CameraMode::ROTATE) {
    turntableRadius -= static_cast<float>(yoffset) * zoomScale;
    if (turntableRadius < 1.0f) turntableRadius = 1.0f;
    updateView();
  }
}


void Camera::update(double deltaTime) {
  lookingAt = followingGroup ? followingGroup->getGlobalPosition()
                             : glm::vec3(0.0f);
  updateView();
}

void Camera::setMode(CameraMode newMode) {
  if (newMode != mode) {
    syncInternalState();
    if (newMode == CameraMode::ROTATE) firstMouse = true;
  }
  mode = newMode;

  GLFWwindow* window = glfwGetCurrentContext();
  glfwSetInputMode(window, GLFW_CURSOR,
                   mode == CameraMode::ROTATE ? GLFW_CURSOR_DISABLED
                                              : GLFW_CURSOR_NORMAL);
}

void Camera::setFollowingGroup(Group* group) {
  followingGroup = group;
  lookingAt = followingGroup ? followingGroup->getGlobalPosition()
                             : glm::vec3(0.0f);
  syncInternalState();
}

void Camera::setTurntableRadius(float r) {
  turntableRadius = r;
  if (turntableRadius < 1.0f) turntableRadius = 1.0f;

  float len = glm::length(relativeOffset);
  if (len > 0.001f) {
    relativeOffset = (relativeOffset / len) * turntableRadius;
  } else {
    relativeOffset = glm::vec3(0.0f, 0.0f, turntableRadius);
  }

  updateView();
}

void Camera::setZoomScale(float scale) {
  zoomScale = scale;
  if (zoomScale < 0.1f) zoomScale = 0.1f;
  if (zoomScale > 100.0f) zoomScale = 100.0f;
}
