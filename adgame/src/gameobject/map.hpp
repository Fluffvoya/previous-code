#ifndef ADGAME_MAP_HPP
#define ADGAME_MAP_HPP

#include "actor.hpp"
#include "src/component/sprite.hpp"
#include "camera2d.hpp"

class Map : public Actor {
    GAMEOBJECT(Actor, Map)
public:
    Map();

    explicit Map(Camera2D *camera);

    Camera2D *camera{};

    void start() override;

    void update() override;

};


#endif //ADGAME_MAP_HPP
