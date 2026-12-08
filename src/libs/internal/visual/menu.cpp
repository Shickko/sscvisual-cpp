#include <graphics/glfw_window.h>
#include <visual/menu.h>
#include <imgui.h>

using namespace internal::visual::menu;
static void render_menu_file() {
  if (ImGui::MenuItem("New Window")) {}
  if (ImGui::MenuItem("Close Window")) {
    internal::graphics::glfw_window_close(
    internal::graphics::glfw_window_get());
  }
}
static void render_menu_edit() {
  if (ImGui::MenuItem("Preference")) {}
}
static void render_menu_help() {
  if (ImGui::MenuItem("About")) {

  }
}
void internal::visual::menu::render(void) {
  if (ImGui::BeginMainMenuBar()) {
    if (ImGui::BeginMenu("File")) {
      render_menu_file();
      ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Edit")) {
      render_menu_edit();
      ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Help")) {
      render_menu_help();
      ImGui::EndMenu();
    }
    ImGui::EndMainMenuBar();
  }
}
