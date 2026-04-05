#ifndef ADGAME_RED_HPP
#define ADGAME_RED_HPP

#include <glm/glm.hpp>
#include "sprite.hpp"

//红温组件
class Red {
public:
    void setSprite(Sprite &sprite);

    void begin(int64_t time);

    void run();

private:
    Sprite *_sprite{};
    int64_t _time{};
    glm::vec4 _color{1, 0.5, 0.5, 1};
    glm::vec4 _originColor{1, 1, 1, 1};
};


#endif //ADGAME_RED_HPP
