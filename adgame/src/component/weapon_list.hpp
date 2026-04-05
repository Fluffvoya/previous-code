#ifndef ADGAME_WEAPON_LIST_HPP
#define ADGAME_WEAPON_LIST_HPP


#include <cstdint>
#include "sprite.hpp"
#include "transform2d.hpp"
#include <array>

class WeaponList {
public:
    WeaponList();

    ~WeaponList();

    void render();

    void levelUp();

    Sprite sprite{};
    int32_t ap{};
    Transform2D *center{};
    float radius{250};
private:
    int32_t _level{0};
    int32_t _num{};
    float _rotationSpeed{};
    std::array<Transform2D, 8> _list{};
};


#endif //ADGAME_WEAPON_LIST_HPP
