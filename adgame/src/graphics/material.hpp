#ifndef ADGAME_MATERIAL_HPP
#define ADGAME_MATERIAL_HPP

#include "texture2d.hpp"
#include "shader_library.hpp"
#include <glm/glm.hpp>


struct Material {
    Material();

    ~Material();

    Texture2D *texture{};
    Shader *shader = &ShaderLibrary::defaultShader();
    glm::vec4 color = {1, 1, 1, 1};

    void use(const glm::mat4 &MVPMatrix) const;

    void unuse() const;
};


#endif //ADGAME_MATERIAL_HPP
