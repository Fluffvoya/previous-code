#include "player.hpp"
#include "SDL.h"
#include "src/window/time.hpp"

void Player::onContact(const Contactable &obj) {
}

void Player::onEnter(const Contactable &obj) {
    print("player Enter", obj.tag);
}

void Player::start() {
    Super::start();
    weaponList.sprite.bindVertex();
}

void Player::update() {
    Super::update();
    addBox();
    auto currentKeyState = SDL_GetKeyboardState(nullptr);
    if (currentKeyState[SDL_SCANCODE_W]) {
        transform.position.y += speed * Time::getDeltaTime();
        frameAnimation.play("steveRun");
    }
    if (currentKeyState[SDL_SCANCODE_A]) {
        transform.position.x -= speed * Time::getDeltaTime();
        frameAnimation.play("steveRun");
    }
    if (currentKeyState[SDL_SCANCODE_S]) {
        transform.position.y -= speed * Time::getDeltaTime();
        frameAnimation.play("steveRun");
    }
    if (currentKeyState[SDL_SCANCODE_D]) {
        transform.position.x += speed * Time::getDeltaTime();
        frameAnimation.play("steveRun");
    }
    if (!currentKeyState[SDL_SCANCODE_W] && !currentKeyState[SDL_SCANCODE_A] && !currentKeyState[SDL_SCANCODE_S] &&
        !currentKeyState[SDL_SCANCODE_D]) {
        frameAnimation.stop();
    }
    frameAnimation.run();
    weaponList.render();
    red.run();
}



