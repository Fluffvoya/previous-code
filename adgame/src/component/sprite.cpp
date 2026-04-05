#include "sprite.hpp"
#include "../graphics/vertex_layout.hpp"

Sprite::Sprite() = default;

Sprite::~Sprite() {
    if (_vbo != 0)
        glDeleteBuffers(1, &_vbo);
    if (_ebo != 0)
        glDeleteBuffers(1, &_ebo);
    if (_vao != 0)
        glDeleteVertexArrays(1, &_vao);
}

void Sprite::draw(const glm::mat4 &MVPMatrix) {
    glBindVertexArray(_vao);
    if (material) {
        material->use(MVPMatrix * glm::scale(glm::mat4(1.0), glm::vec3{size.x, size.y, 1}));
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
    }
}

void Sprite::bindVertex() {
    glm::vec4 uv = {0, 0, 1, 1};
    float vertices[] = {
            -0.5, -0.5, uv.x, uv.w, // 左上
            0.5, -0.5, uv.z, uv.w, // 右上
            -0.5, 0.5, uv.x, uv.y, // 左下
            0.5, 0.5, uv.z, uv.y // 右下
    };
    uint32_t indices[] = {0, 1, 2, 3, 2, 1};

    glGenVertexArrays(1, &_vao);
    glBindVertexArray(_vao);

    glGenBuffers(1, &_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, _vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glGenBuffers(1, &_ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices,
                 GL_STATIC_DRAW);

    vertexAttribBind(VertexLayout::P2fT2f);
}