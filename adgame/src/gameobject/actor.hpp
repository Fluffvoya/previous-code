#ifndef ADGAME_ACTOR_HPP
#define ADGAME_ACTOR_HPP

#include "game_object.hpp"
#include "src/component/sprite.hpp"
#include "src/component/transform2d.hpp"

class Actor : public GameObject {
    GAMEOBJECT(GameObject, Actor)
public:
    ~Actor() override;

    void start() override;

    void update() override;

    void destroy() override;

    Transform2D transform{};
    Sprite sprite{};

};

#endif //ADGAME_ACTOR_HPP
