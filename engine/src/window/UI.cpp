#include "UI.hpp"

#include <tinyfiledialogs/tinyfiledialogs.h>

#include "engine/Engine.hpp"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "scene/Scene.hpp"

namespace {
const char* LightTypeName(LightType type) {
  switch (type) {
    case LightType::Point:
      return "Point Light";
    case LightType::Directional:
      return "Directional Light";
    case LightType::Spotlight:
      return "Spotlight";
  }

  return "Light";
}

void DrawLightsPanel(Engine* engine) {
  std::vector<Light>& lights = engine->getLights();

  ImGui::Text("Lights: %zu", lights.size());
  if (lights.size() > 8) {
    ImGui::TextColored(ImVec4(1.0f, 0.75f, 0.2f, 1.0f),
                       "Only 8 lights are supported. Extra lights are ignored.");
  }

  for (size_t i = 0; i < lights.size(); ++i) {
    Light& light = lights[i];

    ImGui::PushID(static_cast<int>(i));
    const std::string label = std::string(LightTypeName(light.type)) + " " +
                              std::to_string(i + 1);
    if (ImGui::TreeNodeEx(label.c_str(), ImGuiTreeNodeFlags_DefaultOpen)) {
      const char* types[] = {"Point", "Directional", "Spotlight"};
      int currentType = 0;
      if (light.type == LightType::Directional) currentType = 1;
      if (light.type == LightType::Spotlight) currentType = 2;

      if (ImGui::Combo("Type", &currentType, types, IM_ARRAYSIZE(types))) {
        if (currentType == 0) light.type = LightType::Point;
        if (currentType == 1) light.type = LightType::Directional;
        if (currentType == 2) light.type = LightType::Spotlight;
        engine->refreshLights();
      }

      if (light.type == LightType::Point ||
          light.type == LightType::Spotlight) {
        ImGui::DragFloat3("Position", &light.position.x, 0.05f);
      }

      if (light.type == LightType::Directional ||
          light.type == LightType::Spotlight) {
        ImGui::DragFloat3("Direction", &light.direction.x, 0.05f);
      }

      if (light.type == LightType::Spotlight) {
        ImGui::SliderFloat("Cutoff", &light.cutoff, 0.0f, 90.0f, "%.1f");
      }

      if (ImGui::Button("Remove")) {
        engine->removeLight(i);
        ImGui::TreePop();
        ImGui::PopID();
        --i;
        continue;
      }

      ImGui::TreePop();
    }
    ImGui::PopID();
  }

  if (ImGui::Button("Add Light")) {
    ImGui::OpenPopup("Add Light");
  }

  if (ImGui::BeginPopup("Add Light")) {
    if (ImGui::MenuItem("Point Light")) {
      Light light;
      light.type = LightType::Point;
      light.position = glm::vec3(0.0f, 2.0f, 0.0f);
      engine->addLight(light);
    }
    if (ImGui::MenuItem("Directional Light")) {
      Light light;
      light.type = LightType::Directional;
      light.direction = glm::vec3(1.0f, 1.0f, 1.0f);
      engine->addLight(light);
    }
    if (ImGui::MenuItem("Spotlight")) {
      Light light;
      light.type = LightType::Spotlight;
      light.position = glm::vec3(0.0f, 2.0f, 0.0f);
      light.direction = glm::vec3(0.0f, -1.0f, 0.0f);
      light.cutoff = 45.0f;
      engine->addLight(light);
    }
    ImGui::EndPopup();
  }
}
}  // namespace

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

      ImGui::Spacing();
      float scale = cam.getZoomScale();
      if (ImGui::SliderFloat("Zoom Speed", &scale, 0.1f, 100.0f, "%.2f", ImGuiSliderFlags_Logarithmic)) {
        cam.setZoomScale(scale);
      }
    }

    if (ImGui::CollapsingHeader("Frustum Culling", ImGuiTreeNodeFlags_DefaultOpen)) {
      bool culling = engine->isFrustumCullingEnabled();
      if (ImGui::Checkbox("Enabled##Frustum", &culling)) {
        engine->setFrustumCullingEnabled(culling);
      }
      ImGui::SameLine();
      bool auxCam = engine->isAuxFrustumCamEnabled();
      if (ImGui::Checkbox("Aux Frustum Cam##Aux", &auxCam)) {
        engine->setAuxFrustumCamEnabled(auxCam);
      }
      float auxDist = engine->getAuxCamDistance();
      if (ImGui::InputFloat("Aux Cam Distance", &auxDist, 10.0f, 100.0f, "%.0f")) {
        if (auxDist < 1.0f) auxDist = 1.0f;
        engine->setAuxCamDistance(auxDist);
      }
      ImGui::Text("Models Rendered: %d", engine->getModelsRendered());
      ImGui::Text("Models Culled: %d", engine->getModelsCulled());
    }

    if (ImGui::CollapsingHeader("Lights", ImGuiTreeNodeFlags_DefaultOpen)) {
      DrawLightsPanel(engine);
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
