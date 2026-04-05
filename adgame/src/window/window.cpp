#include "window.hpp"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include "src/error/printer.hpp"
#include "../graphics/renderer2d.hpp"

static glm::ivec4 getViewport(glm::ivec2 windowSize, float aspect) {
    // 计算窗口的长宽比
    float windowAspect =
            static_cast<float>(windowSize.x) / static_cast<float>(windowSize.y);

    int viewportWidth, viewportHeight;
    int xOffset = 0, yOffset = 0;

    if (windowAspect > aspect) {
        // 窗口宽度过大
        viewportHeight = windowSize.y;
        viewportWidth =
                static_cast<int>(static_cast<float>(viewportHeight) * aspect);
        xOffset = (windowSize.x - viewportWidth) / 2;
    } else {
        // 窗口高度过大
        viewportWidth = windowSize.x;
        viewportHeight =
                static_cast<int>(static_cast<float>(viewportWidth) / aspect);
        yOffset = (windowSize.y - viewportHeight) / 2;
    }
    return {xOffset, yOffset, viewportWidth, viewportHeight};
}

Window::Window(const char *title, int w, int h) : _width(w), _height(h) {
    // SDL初始化
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        eprint("Failed to init SDL.");
        return;
    }

    // 设置 OpenGL 属性
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS,
                        SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,
                        SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

    // 窗口初始化
    _window = SDL_CreateWindow(
            title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, w, h,
            SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    if (!_window) {
        eprint("Failed to create SDL Window.");
        return;
    }
    // 上下文初始化
    _glContext = SDL_GL_CreateContext(_window);
    if (!_glContext) {
        eprint("Failed to create OpenGL context.");
        return;
    }
    SDL_GL_MakeCurrent(_window, _glContext);
    // 初始化 Glad
    if (!gladLoadGLLoader((GLADloadproc) SDL_GL_GetProcAddress)) {
        eprint("Failed to initialize GLAD");
        return;
    }
    // 打印 OpenGL 版本
    print("OpenGL Version: ", glGetString(GL_VERSION));
    // 默认背景色
    glClearColor(0, 0, 0, 1.0f);
}

Window::~Window() {
    SDL_GL_DeleteContext(_glContext);
    SDL_DestroyWindow(_window);
    SDL_Quit();
}

void Window::pollEvent() {
    while (SDL_PollEvent(&_event)) {
        if (_event.type == SDL_QUIT) {
            _isQuit = true;
        }
        if (_event.type == SDL_WINDOWEVENT) {
            if (_event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
                int newWidth = _event.window.data1;
                int newHeight = _event.window.data2;
                resetSize(newWidth, newHeight);
            }
        }
    }
}

void Window::swap() { SDL_GL_SwapWindow(_window); }

void Window::clear() { glClear(GL_COLOR_BUFFER_BIT); }

bool Window::isQuit() const { return _isQuit; }

void Window::resetSize(int width, int height) {
    _width = width;
    _height = height;
    auto viewport = getViewport({width, height}, 16.0 / 9.0);
    if (Renderer2D::_camera) {
        viewport = getViewport({width, height}, Renderer2D::_camera->getAspect());
    }
    glViewport(viewport.x, viewport.y, viewport.z, viewport.w);
}

SDL_Window *Window::getHandle() const { return _window; }

SDL_Event *Window::getEvent() { return &_event; }

