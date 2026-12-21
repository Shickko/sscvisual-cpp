#ifndef INTERNAL_H_GRAPHICS_GLFW_WIN
#define INTERNAL_H_GRAPHICS_GLFW_WIN
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <string>

namespace internal::graphics {
  struct glfw_window_t {
    bool initialized { false };
    int window_display_width;
    int window_display_height;
    std::string window_title;
    GLFWwindow* window_data { nullptr };
  };

  const char* glsl_version_get(void);
  bool glfw_window_create(glfw_window_t& win_s);
  void glfw_window_close(glfw_window_t& win_s);
  void glfw_window_destroy(glfw_window_t& win_s);
  void glfw_window_refresh(glfw_window_t& win_s, ImVec4 color);
}

#endif
