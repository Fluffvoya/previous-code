#ifndef ADGAME_PHYSICS_HPP
#define ADGAME_PHYSICS_HPP

#include "contact_listener.hpp"
#include "src/component/sprite.hpp"

class Physics {
public:
    static void init();

    //目标间隔时间，单位秒
    static void run(float step);

    static void addBoxA(glm::vec2 position, float rotation, glm::vec2 size, Contactable *contactObj, size_t group = 0);

    static void addBoxB(glm::vec2 position, float rotation, glm::vec2 size, Contactable *contactObj, size_t group = 0);

private:
    static float _accumulator;      // 时间累积器
    static void internalUpdate(float dt); // 实际物理更新函数
    // 限制每帧最多处理物理更新的次数，避免卡顿时物理无限追赶
    static const int MAX_STEPS_PER_FRAME = 5;
    static std::vector<ContactListener> _listeners;
};


#endif //ADGAME_PHYSICS_HPP
