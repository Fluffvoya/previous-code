#include "time.hpp"
#include "src/error/printer.hpp"

uint64_t Time::_targetFrameTime{1000 / 60};
uint64_t Time::_startTime{};
uint64_t Time::_deltaTime{16};

void Time::begin() {
    _startTime = SDL_GetTicks64();
}

void Time::end() {
    _deltaTime = SDL_GetTicks64() - _startTime;
    if (_deltaTime < _targetFrameTime) {
        SDL_Delay(_targetFrameTime - _deltaTime);
    }
    _deltaTime = SDL_GetTicks64() - _startTime;
}

void Time::setTargetFPS(uint64_t targetFPS) {
    _targetFrameTime = static_cast<uint64_t>(1000.0 / static_cast<double > (targetFPS));
}

float Time::getFPS() {
    return 1000.0f / static_cast<float>(_deltaTime);
}

float Time::getDeltaTime() {
    return static_cast<float>(_deltaTime) / 1000.0f;
}

uint64_t Time::getTime() {
    return SDL_GetTicks64();
}
