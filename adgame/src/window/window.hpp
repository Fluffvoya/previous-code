#ifndef ADGAME_WINDOW_HPP
#define ADGAME_WINDOW_HPP

#define SDL_MAIN_HANDLED

#include <SDL.h>

class Window {
public:
    Window(const char *title, int w, int h);

    ~Window();

    void pollEvent();

    void swap();

    void clear();

    bool isQuit() const;

    void resetSize(int width,int height);

    SDL_Window *getHandle() const;

    SDL_Event *getEvent();

private:
    SDL_Window *_window;
    SDL_Event _event{};
    SDL_GLContext _glContext;
    bool _isQuit = false;
    int _width;
    int _height;
};

#endif //ADGAME_WINDOW_HPP
