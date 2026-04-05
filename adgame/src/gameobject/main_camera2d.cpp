#include "main_camera2d.hpp"
#include "SDL.h"
#include "../graphics/renderer2d.hpp"
#include "src/window/time.hpp"

void MainCamera2D::start() {
    Super::start();
    Renderer2D::setCamera(this);
}

void MainCamera2D::update() {
    Super::update();
    auto currentKeyState = SDL_GetKeyboardState(nullptr);
    if (currentKeyState[SDL_SCANCODE_W]) {
        transform.position.y += speed * Time::getDeltaTime();
    }
    if (currentKeyState[SDL_SCANCODE_A]) {
        transform.position.x -= speed * Time::getDeltaTime();
    }
    if (currentKeyState[SDL_SCANCODE_S]) {
        transform.position.y -= speed * Time::getDeltaTime();
    }
    if (currentKeyState[SDL_SCANCODE_D]) {
        transform.position.x += speed * Time::getDeltaTime();
    }
}
