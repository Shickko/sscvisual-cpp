#include <graphics/glfw_window.h>
#include <visual/sscv_main.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_glfw.h>
#include <imgui.h>
#ifdef IMGUI_IMPL_OPENGL_ES2
#include <GLES2/gl2.h>
#endif
#include <GLFW/glfw3.h>
#include <iostream>

int main(int argc, char* argv[]) {
  GLFWwindow* window = internal::graphics::glfw_window_create();
  bool sscv_status   = internal::visual::sscv_main_init();
  if (window == NULL || !sscv_status)
    return 1;
  while (!glfwWindowShouldClose(window)) {
    glfwPollEvents();
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    internal::visual::sscv_main();
    ImGui::Render();
    internal::graphics::glfw_window_refresh(window, ImVec4());
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    glfwSwapBuffers(window);
  }
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();
  internal::graphics::glfw_window_destroy(window);
  std::cout << "[[SSCV >> session end >> shutdown called" << std::endl;
  return 0;
}
