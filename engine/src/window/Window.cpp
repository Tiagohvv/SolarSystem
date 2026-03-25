#include <GL/glew.h>

#include "Window.hpp"


#include <string>

#include "Logger.hpp"
#include "window/Settings.hpp"

static debug::Logger logger;
GLFWwindow* Window::glfwWindow = nullptr;
int Window::framerate = -1;
unsigned int Window::width = 0;
unsigned int Window::height = 0;

bool Window::initialize(DisplaySettings* settings, const char* title) {
  Window::width = settings->width;
  Window::height = settings->height;

  if (glfwInit() == GLFW_FALSE) {
    logger.error("Failed to initialize GLFW.");
    return false;
  }

  glfwWindowHint(GLFW_SAMPLES, 16);

  if (settings->fullscreen) {
    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);
    settings->width = mode->width;
    settings->height = mode->height;
    Window::width = settings->width;
    Window::height = settings->height;
    glfwWindow = glfwCreateWindow(width, height, title, monitor, nullptr);
  } else {
    glfwWindow = glfwCreateWindow(width, height, title, nullptr, nullptr);
  }

  if (glfwWindow == nullptr) {
    logger.error("Failed to create GLFW window.");
    glfwTerminate();
    return false;
  }

  glfwMakeContextCurrent(glfwWindow);

  GLenum glewErr = glewInit();
  if (glewErr != GLEW_OK) {
    logger.error(std::string("Failed to initialize GLEW: ") +
                 reinterpret_cast<const char*>(glewGetErrorString(glewErr)));
    glfwDestroyWindow(glfwWindow);
    glfwTerminate();
    return false;
  }

  return true;
}

void Window::setFramerate(int framerate) {
  if ((framerate != -1) != (Window::framerate != -1)) {
    glfwSwapInterval(framerate == -1);
  }
  Window::framerate = framerate;
}

GLFWwindow* Window::getGlfwWindow() { return glfwWindow; }

void Window::terminate() {
  glfwDestroyWindow(glfwWindow);
  glfwTerminate();
}

void Window::setWindowSize(unsigned int width, unsigned int height) {
  Window::width = width;
  Window::height = height;
}
