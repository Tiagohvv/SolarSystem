#include "Camera.hpp"

void Camera::render() {
  gluLookAt(position.x, position.y, position.z, lookingAt.x, lookingAt.y,
            lookingAt.z, up.x, up.y, up.z);
}

void Camera::setPosition(glm::vec3 position) { this->position = position; }

void Camera::setLookingAt(glm::vec3 lookingAt) { this->lookingAt = lookingAt; }

void Camera::setUp(glm::vec3 up) { this->up = up; }

void Camera::setFov(float fov) { this->fov = fov; }

void Camera::setNear(float near) { this->near = near; }

void Camera::setFar(float far) { this->far = far; }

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
    turntableRadius -= static_cast<float>(yoffset);
    if (turntableRadius < 1.0f) turntableRadius = 1.0f;
    updateView();
  }
}

void Camera::updateView() {
  if (Camera::mode == CameraMode::ROTATE) {
    float radians = glm::radians(yaw);
    float pitchRadians = glm::radians(pitch);
    position.x =
        lookingAt.x + turntableRadius * cos(pitchRadians) * cos(radians);
    position.y = lookingAt.y + turntableRadius * sin(pitchRadians);
    position.z =
        lookingAt.z + turntableRadius * cos(pitchRadians) * sin(radians);
  }
}

void Camera::update(double deltaTime) {}

void Camera::setMode(CameraMode newMode) {
  if (newMode == CameraMode::ROTATE && mode != CameraMode::ROTATE) {
    glm::vec3 offset = position - lookingAt;
    turntableRadius = glm::length(offset);

    if (turntableRadius > 0.0f) {
      pitch = glm::degrees(asin(offset.y / turntableRadius));
      yaw = glm::degrees(atan2(offset.z, offset.x));
    }

    firstMouse = true;
  }

  mode = newMode;

  GLFWwindow* window = glfwGetCurrentContext();
  if (mode == CameraMode::ROTATE) {
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
  } else {
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
  }
}
