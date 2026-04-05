#include "frame_animation.hpp"
#include "src/error/printer.hpp"
#include "src/window/time.hpp"

void FrameAnimation::play(const std::string &animationName) {
    if (state.animationName == animationName) return;
    stop();
    if (!_sprite) {
        return;
    }
    auto iter = _frameAnimationList.find(animationName);
    if (iter == _frameAnimationList.end()) {
        eprint("Animation ", animationName, " does not exist.");
        return;
    }
    if (iter->second->frameList.empty()) {
        eprint("Animation ", animationName, " is empty.");
        return;
    }
    state.isPlay = true;
    state.animationName = animationName;
}

void FrameAnimation::stop() {
    state.isPlay = false;
    state.animationName = "";
    _frame = 0;
    _timeStep = 0;
    if (_stopMaterial) {
        _sprite->material = _stopMaterial;
    }
}

void FrameAnimation::run() {
    if (!state.isPlay || state.animationName.empty()) {
        return;
    }
    auto iter = _frameAnimationList.find(state.animationName);
    if (iter->second->frameList.size() == 1) {
        _sprite->material = iter->second->frameList.front();
        return;
    }
    _timeStep += static_cast<uint64_t>(Time::getDeltaTime() * 1000);
    while (_timeStep >= static_cast<uint64_t>(1000.0 / static_cast<double>(iter->second->FPS))) {
        _frame += 1;
        _timeStep -= static_cast<uint64_t>(1000.0 / static_cast<double>(iter->second->FPS));
    }
    _frame %= iter->second->frameList.size();
    _sprite->material = iter->second->frameList[_frame];
}

void FrameAnimation::addAnimation(const std::string &name, const std::string &resName) {
    auto iter = _frameAnimationList.find(name);
    if (iter != _frameAnimationList.end()) {
        eprint("Animation ", name, " has existed.");
    }
    auto animation = ResourceLoader::loadFrameAnimationClip(resName);
    if (animation) {
        _frameAnimationList[name] = animation;
    }
}

void FrameAnimation::setSprite(Sprite *sprite) {
    _sprite = sprite;
    _stopMaterial = sprite->material;
}