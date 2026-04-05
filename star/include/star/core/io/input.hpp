#ifndef STAR_INPUT_HPP
#define STAR_INPUT_HPP

#include "star/core/os/key.hpp"
#include "star/def.hpp"

struct GLFWwindow;

namespace star {
class STAR_API Input {
  public:
    static void init(GLFWwindow *window);
    static bool isKeyPressed(Key key);
    static bool isMouseButtonPressed(int key);

  private:
    static GLFWwindow *_window;
};
} // namespace star

#endif // STAR_INPUT_HPP
