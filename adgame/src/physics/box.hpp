#ifndef ADGAME_BOX_HPP
#define ADGAME_BOX_HPP

#include <glm/glm.hpp>
#include <cmath>
#include "contactable.hpp"

struct Box {
    glm::vec2 position{}; // 中心点位置
    float rotation{};      // 旋转角度（弧度）
    glm::vec2 size{};      // 宽度和高度
    Contactable *contactObj;
};

bool operator&&(const Box &a, const Box &b);

#endif //ADGAME_BOX_HPP
