#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include "camera2d.hpp"

glm::mat4 &Camera2D::getViewProjectionMat() {
    auto viewMatrix =
            glm::rotate(glm::mat4(1.0f), glm::radians(-transform.rotation), glm::vec3(0.0, 0.0, 1.0));
    viewMatrix = translate(viewMatrix, {-transform.position, 0.0});
    auto projectionMatrix = glm::ortho(-viewport.x / 2, viewport.x / 2,
                                       -viewport.y / 2, viewport.y / 2, -1.0f, 1.0f);

    _viewingMatrix = projectionMatrix * viewMatrix;
    return _viewingMatrix;
}

float Camera2D::getAspect() {
    return viewport.x / viewport.y;
}

Camera2D::~Camera2D() = default;
