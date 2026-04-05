#ifndef ADGAME_CAMERA2D_HPP
#define ADGAME_CAMERA2D_HPP

#include <glm/glm.hpp>
#include "game_object.hpp"
#include "camera.hpp"
#include "src/component/transform2d.hpp"

class Camera2D : public GameObject, public Camera {
    GAMEOBJECT(GameObject, Camera2D)
public:
    ~Camera2D() override;

    Transform2D transform{};
    glm::vec2 viewport{1920, 1080};

    glm::mat4 &getViewProjectionMat() override;

    float getAspect() override;

private:
    glm::mat4 _viewingMatrix;
};


#endif //ADGAME_CAMERA2D_HPP
