#ifndef ADGAME_MAIN_CAMERA2D_HPP
#define ADGAME_MAIN_CAMERA2D_HPP

#include "camera2d.hpp"

class MainCamera2D : public Camera2D {
    GAMEOBJECT(Camera2D, MainCamera2D)
public:
    void start() override;
    void update()override;
    float speed = 300;
};

#endif //ADGAME_MAIN_CAMERA2D_HPP
