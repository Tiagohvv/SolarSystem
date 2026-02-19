#include "Camera.hpp"

void Camera::render() {
  gluLookAt(position.x, position.y, position.z, lookingAt.x, lookingAt.y,
            lookingAt.z, up.x, up.y, up.z);
}

void Camera::setPosition(glm::vec3 position) { this->position = position; }

void Camera::setLookingAt(glm::vec3 lookingAt) { this->lookingAt = lookingAt; }

void Camera::setUp(glm::vec3 up) { this->up = up; }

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

void Camera::updateView() {
  // vec3 front;
  // front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
  // front.y = sin(glm::radians(pitch));
  // front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

  // lookingAt = position + glm::normalize(front);
}

void Camera::update(double deltaTime) {
    turntableAngle += deltaTime * 3.0f;
    float radians = glm::radians(turntableAngle);
    position.x = lookingAt.x + 4 * cos(45) * cos(radians);
      position.y = lookingAt.y + 4 * sin(45);
      position.z = lookingAt.z + 4 * cos(45) * sin(radians);
  }
