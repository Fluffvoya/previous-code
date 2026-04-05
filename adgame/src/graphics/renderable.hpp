#ifndef ADGAME_RENDERABLE_HPP
#define ADGAME_RENDERABLE_HPP

#include <glm/glm.hpp>

class Renderable {
public:
    virtual void draw(const glm::mat4 &MVPMatrix) = 0;
};

#endif //ADGAME_RENDERABLE_HPP
