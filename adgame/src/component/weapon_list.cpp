#include "weapon_list.hpp"
#include "src/graphics/renderer2d.hpp"
#include "src/window/time.hpp"
#include "src/error/printer.hpp"

WeaponList::WeaponList() = default;

WeaponList::~WeaponList() = default;

void WeaponList::render() {
    if (!center)return;
    for (int i = 0; i < _list.size(); i++) {
        //自转
        _list[i].rotation = 45.0f - (static_cast<float>(i) * 360.f / static_cast<float>(_num) +
                                     _rotationSpeed * static_cast<float>(Time::getTime()) / 1000.0f);
        //公转
        float rotation = static_cast<float>(i) * 360.f / static_cast<float>(_num) +
                         _rotationSpeed * static_cast<float>(Time::getTime()) / 1000.0f;
        _list[i].position.x = radius * glm::sin(glm::radians(rotation)) + center->position.x;
        _list[i].position.y = radius * glm::cos(glm::radians(rotation)) + center->position.y;
        //提交渲染队列
        Renderer2D::submit(&sprite, sprite.order, _list[i].getModelMatrix());
    }
}

void WeaponList::levelUp() {
    _level++;
    switch (_level) {
        case 1: {
            print("a");
            _num = 1;
            _rotationSpeed = 120;
            ap = 3;
            sprite.material = ResourceLoader::loadMaterial("material/weapon/wooden_sword.mat");
        }
    }
}
