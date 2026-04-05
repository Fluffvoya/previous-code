#ifndef ADGAME_CONTACTABLE_HPP
#define ADGAME_CONTACTABLE_HPP

#include "src/gameobject/game_object.hpp"

class Contactable : public GameObject {
public:
    virtual void onContact(const Contactable &obj);
    virtual void onEnter(const Contactable &obj);
};

#endif //ADGAME_CONTACTABLE_HPP
