#include "physics.hpp"
#include "src/graphics/renderer2d.hpp"
#include "src/window/time.hpp"

std::vector<ContactListener> Physics::_listeners{};
float Physics::_accumulator = 0.0f;
const int Physics::MAX_STEPS_PER_FRAME;

void Physics::init() {
}

void Physics::run(float step) {
    // 获取上一帧的时间差（通过你的 Time 类）
    float delta_time = Time::getDeltaTime();

    // 累积时间差
    _accumulator += delta_time;

    // 按固定步长执行物理更新（限制最大步数防止螺旋死亡）
    int steps = 0;
    while (_accumulator >= step && steps < MAX_STEPS_PER_FRAME) {
        internalUpdate(step);
        _accumulator -= step;
        steps++;
    }

    // 防止累积器因浮点误差变为负数
    if (_accumulator < 0.0f) {
        _accumulator = 0.0f;
    }
}

void Physics::addBoxA(glm::vec2 position, float rotation, glm::vec2 size, Contactable *contactObj, size_t group) {
    if (_listeners.size() <= group) {
        _listeners.resize(group + 1);
    }
    _listeners[group].addBoxA({position, rotation, size, contactObj});
}

void Physics::addBoxB(glm::vec2 position, float rotation, glm::vec2 size, Contactable *contactObj, size_t group) {
    if (_listeners.size() <= group) {
        _listeners.resize(group + 1);
    }
    _listeners[group].addBoxB({position, rotation, size, contactObj});
}

void Physics::internalUpdate(float dt) {
    for (auto &i: _listeners) {
        i.contact();
    }
}
