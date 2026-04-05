#include "material.hpp"

Material::Material() = default;

Material::~Material() = default;

void Material::use(const glm::mat4 &MVPMatrix) const {
    shader->use();
    texture->bind();
    shader->setUniformMatrix4fv("MVPMatrix", MVPMatrix);
    shader->setUniform4f("spriteColor", color[0], color[1], color[2],
                         color[3]);
}

void Material::unuse() const {
    shader->unuse();
    texture->unbind();
}

