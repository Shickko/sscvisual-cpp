#ifndef INTERNAL_H_VS_MAIN
#define INTERNAL_H_VS_MAIN
#include <graphics/glfw_window.h>
namespace internal::visual { 
  enum Exceptions {
    MISSING_WINDATA = 100,
    MISSING_CONFIG  = 101
  };
  enum VisualObj {
    NONE, VSPROFILE
  };
  class Visual {
    private:
      internal::graphics::glfw_window_t& win_;
    public:
      VisualObj current_view { NONE };

      Visual(internal::graphics::glfw_window_t& glfw_window);
      ~Visual();
      void Draw(void);
      void Update(void); 
      inline internal::graphics::glfw_window_t& GetWindow(void)
      { return win_; }
  };
}
#endif
