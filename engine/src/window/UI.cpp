#include "UI.hpp"

#include <tinyfiledialogs/tinyfiledialogs.h>

#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

void UI::initialize(Window* window) {
  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  this->io = &ImGui::GetIO();
  (void)io;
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
  lastFpsUpdate = now - 1.0;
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

  ImGui::Render();
}

void UI::postRender() {
  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void UI::shutdown() {
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();
}
