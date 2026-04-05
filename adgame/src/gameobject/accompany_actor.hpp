#ifndef ADGAME_ACCOMPANY_ACTOR_HPP
#define ADGAME_ACCOMPANY_ACTOR_HPP

#include "actor.hpp"

class AccompanyActor:public Actor {
    GAMEOBJECT(Actor,AccompanyActor)
public:
    Transform2D offset{};

    Transform2D* accompanyTransform{};

    void update() override;

};


#endif //ADGAME_ACCOMPANY_ACTOR_HPP
