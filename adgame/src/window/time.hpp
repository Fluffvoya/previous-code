#ifndef ADGAME_TIME_HPP
#define ADGAME_TIME_HPP

#include <SDL.h>

class Time {
public:

    static void begin();

    static void end();

    static void setTargetFPS(uint64_t targetFPS);

    static float getFPS();

    //单位秒
    static float getDeltaTime();

    //单位毫秒
    static uint64_t getTime();

private:
    static uint64_t _startTime;
    static uint64_t _deltaTime;
    static uint64_t _targetFrameTime;

};

#endif //ADGAME_TIME_HPP
