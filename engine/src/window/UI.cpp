#include "UI.hpp"

#include <tinyfiledialogs/tinyfiledialogs.h>

#include "engine/Engine.hpp"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "scene/Scene.hpp"

void UI::initialize(Window* window) {
  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  this->io = &ImGui::GetIO();
  ImGui::StyleColorsDark();
  ImGui_ImplGlfw_InitForOpenGL(window->getGlfwWindow(), true);
  ImGui_ImplOpenGL3_Init("#version 130");
  this->window = window;
  io->FontGlobalScale = 1.0f;
}

void UI::render() {
  ImGui_ImplOpenGL3_NewFrame();
  ImGui_ImplGlfw_NewFrame();
  ImGui::NewFrame();

  double now = ImGui::GetTime();
  if (now - lastFpsUpdate >= 1.0) {
    fps = io->Framerate;
    lastFpsUpdate = now;
  }

  ImGui::SetNextWindowPos(ImVec2(10, 40), ImGuiCond_Always);
  ImGui::Begin(
      "Performance", nullptr,
      ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize);
  ImGui::Text("FPS: %.f", fps);
  ImGui::End();

  ImGui::Begin("Inspector");
  Engine* engine =
      static_cast<Engine*>(glfwGetWindowUserPointer(window->getGlfwWindow()));
  if (engine) {
    if (ImGui::CollapsingHeader("Camera", ImGuiTreeNodeFlags_DefaultOpen)) {
      Camera& cam = engine->getCamera();
      Group* currentFollow = cam.getFollowingGroup();

      std::vector<Group*> namedGroups;
      engine->getScene()->findNamedGroups(namedGroups);

      const char* preview =
          currentFollow ? currentFollow->getName().c_str() : "Origem";
      if (ImGui::BeginCombo("Follow", preview)) {
        if (ImGui::Selectable("Origem", currentFollow == nullptr)) {
          cam.setFollowingGroup(nullptr);
        }
        for (auto* group : namedGroups) {
          if (ImGui::Selectable(group->getName().c_str(),
                                currentFollow == group)) {
            cam.setFollowingGroup(group);
          }
        }
        ImGui::EndCombo();
      }
    }

    Scene* scene = engine->getScene();
    if (scene) {
      DrawGroupTree(*scene->getRoot(), "World", NodeType::WORLD);
    }
  }
  ImGui::End();

  ImGui::Render();
}

bool SceneTreeNode(const char* label, NodeType type, bool hasChildren,
                   bool startOpen) {
  const char* icon;
  switch (type) {
    case NodeType::WORLD:
      icon = "[W]";
      break;
    case NodeType::CAMERA:
      icon = "[C]";
      break;
    case NodeType::GROUP:
      icon = "[G]";
      break;
    case NodeType::MODEL:
      icon = "[M]";
      break;
    default:
      icon = "[ ]";
      break;
  }

  ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_SpanAvailWidth;
  if (!hasChildren)
    flags |= ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;
  if (startOpen) flags |= ImGuiTreeNodeFlags_DefaultOpen;

  std::string fullLabel = std::string(icon) + " " + label;
  bool open = ImGui::TreeNodeEx(fullLabel.c_str(), flags);

  return hasChildren && open;
}

void DrawGroupTree(const Group& group, const std::string& name, NodeType type) {
  if (SceneTreeNode(name.c_str(), type, true, type == NodeType::WORLD)) {
    if (type == NodeType::WORLD) {
      SceneTreeNode("Camera", NodeType::CAMERA, false, false);
    }

    int i = 0;
    for (const auto& child : group.getChildren()) {
      ImGui::PushID(i++);
      DrawGroupTree(child, "Group", NodeType::GROUP);
      ImGui::PopID();
    }

    for (const auto& model : group.getModels()) {
      ImGui::PushID(i++);
      SceneTreeNode(model.getName().c_str(), NodeType::MODEL, false, false);
      ImGui::PopID();
    }
    ImGui::TreePop();
  }
}

void UI::postRender() {
  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void UI::shutdown() {
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();
}
