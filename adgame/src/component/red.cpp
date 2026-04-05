#include "red.hpp"
#include "src/window/time.hpp"

void Red::begin(int64_t time) {
    if (!_sprite)return;
    _time = time;
    _originColor = _sprite->material->color;
}

void Red::run() {
    if (!_sprite)return;
    if (_time <= 0) {
        _time = 0;
        _sprite->material->color = _originColor;
        return;
    }
    _time -= static_cast<int64_t>(1000 * Time::getDeltaTime());
    _sprite->material->color = _color;
}

void Red::setSprite(Sprite &sprite) {
    _sprite = &sprite;
    _originColor = sprite.material->color;
}
