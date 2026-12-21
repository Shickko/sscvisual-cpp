#ifndef INTERNAL_H_VS_MAIN
#define INTERNAL_H_VS_MAIN
#define MAIN_ERR_NO_WINDT  (100)
#define MAIN_ERR_NO_CONF   (101)
#include <graphics/glfw_window.h>
namespace internal::visual { 
  enum VisualObj {
    NONE, VSPROFILE
  };
  class Visual {
    private:
      internal::graphics::glfw_window_t& win_;
    public:
      VisualObj current_view { NONE };

      Visual(internal::graphics::glfw_window_t& glfw_window);
      void Draw(void);
      void Update(void); 
      inline internal::graphics::glfw_window_t& GetWindow(void)
      { return win_; }
  };
}
#endif
