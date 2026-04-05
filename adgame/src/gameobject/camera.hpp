#ifndef ADGAME_CAMERA_HPP
#define ADGAME_CAMERA_HPP

struct Camera {
    virtual glm::mat4 &getViewProjectionMat() = 0;

    virtual float getAspect() = 0;
};

#endif //ADGAME_CAMERA_HPP
