#include <graphics/glfw_window.h>
#include <cstdio>

namespace internal::graphics {
  static const char* glsl_version;
  static void glfw_error_callback(int err, const char* desc) { 
    fprintf(stderr, "[GLFW] Error %d: %s\n", err, desc); 
  }
}

const char* internal::graphics::glsl_version_get(void) {
  return glsl_version;
}

bool internal::graphics::glfw_window_create(glfw_window_t& win_s) {
  glfwSetErrorCallback(internal::graphics::glfw_error_callback);
  if (!glfwInit()) { return false; }
#if defined(IMGUI_IMPL_OPENGL_ES2)
  glsl_version = "#version 100";
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
  glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
#elif defined(__APPLE__)
  glsl_version = "#version 150";
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#else
  glsl_version = "#version 130";
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
#endif
  GLFWwindow* window = glfwCreateWindow(
    win_s.window_display_width,
    win_s.window_display_height,
    win_s.window_title.c_str(),
    NULL, NULL
  );
  if (window == NULL) { return false; }
  win_s.window_data = window;
  glfwMakeContextCurrent(window);
  glfwSwapInterval(1);
  
  return true;
}

void internal::graphics::glfw_window_close(glfw_window_t& win_s) 
{ glfwSetWindowShouldClose(win_s.window_data, GLFW_TRUE); }

void internal::graphics::glfw_window_destroy(glfw_window_t& win_s) 
{ glfwDestroyWindow(win_s.window_data); glfwTerminate(); win_s.window_data = nullptr; }

void internal::graphics::glfw_window_refresh(glfw_window_t& win_s, ImVec4 color) {
  glfwGetFramebufferSize(
    win_s.window_data, 
    &win_s.window_display_width,
    &win_s.window_display_height
  );
  glViewport(
    0, 0, 
    win_s.window_display_width,
    win_s.window_display_height
  );
  glClearColor(
    color.x * color.w,
    color.y * color.w,
    color.z * color.w,
    color.w
  );
  glClear(GL_COLOR_BUFFER_BIT);
}
