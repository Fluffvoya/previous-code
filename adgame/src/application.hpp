#ifndef ADGAME_APPLICATION_HPP
#define ADGAME_APPLICATION_HPP

#include "src/def/func_ptr.hpp"
#include "src/gameobject/scene.hpp"
#include "src/window/window.hpp"

class Application {
  public:
    Application(const char *name, int w, int h, const std::string &sceneName,
                FuncPtr<Scene *> scene);

    ~Application();

    void run();

  private:
    Window *window{};
};

#endif // ADGAME_APPLICATION_HPP
