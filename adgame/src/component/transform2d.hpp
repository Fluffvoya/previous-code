#ifndef ADGAME_TRANSFORM2D_HPP
#define ADGAME_TRANSFORM2D_HPP

#include <glm/glm.hpp>

struct Transform2D {
    glm::vec2 position{0.0f, 0.0f};
    glm::vec2 scale{1.0, 1.0};
    float rotation = 0.0f;

    glm::mat4 &getModelMatrix();

private:
    glm::mat4 _modelMatrix;

};

#endif //ADGAME_TRANSFORM2D_HPP
