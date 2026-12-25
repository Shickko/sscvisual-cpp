#include <graphics/glfw_window.h>
#include <visual/main.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_glfw.h>
#include <imgui.h>
#ifdef IMGUI_IMPL_OPENGL_ES2
#include <GLES2/gl2.h>
#endif
#include <GLFW/glfw3.h>
#include <iostream>

int main(int argc, char* argv[]) {
  internal::graphics::glfw_window_t win_s = {
    .window_display_width  = 600,
    .window_display_height = 800,
    .window_title = "SSCVInject"
  };

  bool glfw_status = internal::graphics::glfw_window_create(win_s);
  std::cout << std::endl;
  if (!glfw_status) { 
    return 1; 
  }
  try {
    internal::visual::Visual WinMain(win_s);

    while (!glfwWindowShouldClose(win_s.window_data)) {
      glfwPollEvents();
      ImGui_ImplOpenGL3_NewFrame();
      ImGui_ImplGlfw_NewFrame();
      ImGui::NewFrame();
      WinMain.Update();
      ImGui::Render();
      internal::graphics::glfw_window_refresh(win_s, ImVec4());
      ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
      glfwSwapBuffers(win_s.window_data);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    internal::graphics::glfw_window_destroy(win_s);
  }
  catch(internal::visual::Exceptions exp) {
    std::cerr << "[[SSCV >> session end early with code " << exp << std::endl;
  }
  // clean up
  std::cout << "[[SSCV >> session end >> shutdown called" << std::endl;
  return 0;
}
