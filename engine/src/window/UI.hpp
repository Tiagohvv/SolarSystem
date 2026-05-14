#pragma once

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <imgui.h>

#include "../scene/Group.hpp"
#include "../window/Window.hpp"

enum class NodeType { WORLD, CAMERA, GROUP, MODEL };

class UI {
 private:
  Window* window;
  float fps = 0.0f;
  ImGuiIO* io = nullptr;
  double lastFpsUpdate = -1.0;

 public:
  void initialize(Window* window);
  void render();
  void postRender();
  void shutdown();
  void setFPS(float fps) { this->fps = fps; }
};

bool SceneTreeNode(const char* label, NodeType type, bool hasChildren,
                   bool startOpen);

void DrawGroupTree(const Group& group, const std::string& name, NodeType type);
