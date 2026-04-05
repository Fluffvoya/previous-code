#ifndef ADGAME_FRAME_ANIMATION_HPP
#define ADGAME_FRAME_ANIMATION_HPP

#include "../graphics/renderable.hpp"
#include "../resource/resource_loader.hpp"
#include "sprite.hpp"
#include "../animation/frame_animation_clip.hpp"

struct AnimationState {
    std::string animationName{};
    bool isPlay = true;
};

struct FrameAnimation {

    void play(const std::string &animationName);

    void stop();

    void run();

    void setSprite(Sprite *sprite);

    void addAnimation(const std::string &name,const std::string & resName);

    AnimationState state{};
private:
    std::unordered_map<std::string, FrameAnimationClip *> _frameAnimationList;
    uint64_t _frame{0};
    uint64_t _timeStep{0};
    Sprite *_sprite{};
    Material *_stopMaterial{};
};

#endif //ADGAME_FRAME_ANIMATION_HPP
