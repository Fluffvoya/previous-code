#ifndef ADGAME_SPRITE_HPP
#define ADGAME_SPRITE_HPP

#include "../graphics/renderable.hpp"
#include "../graphics/material.hpp"
#include "../resource/resource_loader.hpp"

struct Sprite : public Renderable {
    Sprite();

    ~Sprite();

    Material *material = ResourceLoader::loadMaterial("material/white_block.mat");
    glm::vec2 size = {100, 100};
    uint32_t order = 0xff;

    void draw(const glm::mat4 &MVPMatrix) override;

    void bindVertex();

private:
    GLuint _vao{0};
    GLuint _vbo{0};
    GLuint _ebo{0};
};

#endif //ADGAME_SPRITE_HPP
