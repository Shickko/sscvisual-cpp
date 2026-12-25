#include <visual/menu.h>
#include <imgui.h>

using namespace internal::visual::menu;

static void render_menu_file(internal::visual::Visual& tar) {
  if (ImGui::MenuItem("New Window")) {

  }
  if (ImGui::MenuItem("Close Window")) {
    internal::graphics::glfw_window_close(tar.GetWindow());
  }
}
static void render_menu_edit(internal::visual::Visual& tar) {
  if (ImGui::MenuItem("Preference")) {}
}
static void render_menu_view(internal::visual::Visual& tar) {
  if (ImGui::MenuItem("Home", NULL, (tar.current_view == internal::visual::VSPROFILE ? true : false))) {
    tar.current_view = internal::visual::VSPROFILE;
  }
}
static void render_menu_tools(internal::visual::Visual& tar) {

}
static void render_menu_help(internal::visual::Visual& tar) {
  if (ImGui::MenuItem("About")) {

  }
}
void internal::visual::menu::render(internal::visual::Visual& tar) {
  if (ImGui::BeginMainMenuBar()) {
    if (ImGui::BeginMenu("File")) {
      render_menu_file(tar);
      ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Edit")) {
      render_menu_edit(tar);
      ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("View")) {
      render_menu_view(tar);
      ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Tools")) {
      render_menu_tools(tar);
      ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Help")) {
      render_menu_help(tar);
      ImGui::EndMenu();
    }
    ImGui::EndMainMenuBar();
  }
}
