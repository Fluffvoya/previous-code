#ifndef STAR_TIME_STEP_HPP
#define STAR_TIME_STEP_HPP

#include "star/core/window.hpp"
#include <GLFW/glfw3.h>

namespace star {
class STAR_API TimeStep {
  public:
    static void init(Window *window);
    static void begin();
    static void end();
    static void setTargetFPS(int64_t fps);
    static double getTimeStep();
    static int64_t getFPS();

  private:
    static Window *_window;
    static double _bTime;
    static double _eTime;
    static double _timeStep;
    static int64_t _targetFPS;
};
} // namespace star

#endif // STAR_TIME_STEP_HPP