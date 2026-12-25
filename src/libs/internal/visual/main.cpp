#include <components/config.h>
#include <visual/profile.h>
#include <visual/menu.h>
#include <visual/main.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_glfw.h>
#include <imgui.h>
#include <iostream>
#include <string>
#include <filesystem>

internal::visual::Visual::Visual(internal::graphics::glfw_window_t& glfw_window) : win_(glfw_window) {
  if (glfw_window.window_data == nullptr) {
    throw internal::visual::MISSING_WINDATA;
  }
  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGui::StyleColorsDark();
  ImGuiIO& io = ImGui::GetIO();
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
  ImGui_ImplGlfw_InitForOpenGL(win_.window_data, true);
  ImGui_ImplOpenGL3_Init(internal::graphics::glsl_version_get());

  if (internal::components::conf::sscv_config_init() != SSCVCONF_SUCCESS) {
    throw internal::visual::MISSING_CONFIG;
  }
}

void internal::visual::Visual::Draw() {
  ImGui::Begin(win_.window_title.c_str(), nullptr,
    ImGuiWindowFlags_NoMove     |
    ImGuiWindowFlags_NoResize   |
    ImGuiWindowFlags_NoCollapse |
    ImGuiWindowFlags_NoBringToFrontOnFocus
  );
  internal::visual::menu::render(*this);
  switch (current_view) {
    default: { break; } 
    case internal::visual::VSPROFILE: { 
      internal::visual::profile::render(); 
      break;
    }
  }

  ImGui::End();
}

void internal::visual::Visual::Update() {
  ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding,   0.00f);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.00f);
  ImGui::SetNextWindowSize(ImVec2(
    win_.window_display_width,
    win_.window_display_height
  ));
  ImGui::SetNextWindowPos(ImVec2(0, 0));

  Draw();

  ImGui::PopStyleVar(2);
}


