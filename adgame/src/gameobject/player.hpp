#ifndef ADGAME_PLAYER_HPP
#define ADGAME_PLAYER_HPP

#include "actor.hpp"
#include "src/component/frame_animation.hpp"
#include "src/component/weapon_list.hpp"
#include "src/component/red.hpp"
#include "src/error/printer.hpp"
#include "contact_actor.hpp"

class Player : public ContactActorA {
    GAMEOBJECT(ContactActorA, Player)
public:
    void onContact(const Contactable &obj) override;
    void onEnter(const Contactable &obj) override;

    void start() override;

    void update() override;

    FrameAnimation frameAnimation;
    float speed = 300;
    WeaponList weaponList;
    Red red;
};


#endif //ADGAME_PLAYER_HPP
