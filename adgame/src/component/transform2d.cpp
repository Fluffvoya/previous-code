#include <glm/ext/matrix_transform.hpp>
#include "transform2d.hpp"

glm::mat4 &Transform2D::getModelMatrix() {
    auto transform = glm::translate(glm::mat4(1), glm::vec3{position, 0});
    transform = rotate(transform, glm::radians(rotation), glm::vec3(0, 0, 1));
    transform = glm::scale(transform, glm::vec3(scale, 1));
    _modelMatrix = transform;
    return _modelMatrix;
}
