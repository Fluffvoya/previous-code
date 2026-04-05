#ifndef ADGAME_GAMEOBJECT_HPP
#define ADGAME_GAMEOBJECT_HPP

#include <cstdint>
#include <string>

#define GAMEOBJECT(Base, Derived) \
using Super=Base;

class GameObject {
public:
    GameObject();

    virtual ~GameObject();

    virtual void start();

    virtual void update();

    virtual void destroy();

    std::string tag{};
    uint64_t id = _idAssigner++;
private:
    static uint64_t _idAssigner;
};


#endif //ADGAME_GAMEOBJECT_HPP
