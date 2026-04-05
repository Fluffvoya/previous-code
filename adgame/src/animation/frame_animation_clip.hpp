#ifndef ADGAME_FRAME_ANIMATION_CLIP_HPP
#define ADGAME_FRAME_ANIMATION_CLIP_HPP

#include "../graphics/material.hpp"

struct FrameAnimationClip {
    uint32_t FPS;
    std::vector<Material *> frameList;
};


#endif //ADGAME_FRAME_ANIMATION_CLIP_HPP
