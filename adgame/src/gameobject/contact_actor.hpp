#ifndef ADGAME_CONTACT_ACTOR_HPP
#define ADGAME_CONTACT_ACTOR_HPP

#include "src/physics/contactable.hpp"
#include "src/component/sprite.hpp"
#include "src/component/transform2d.hpp"

class ContactActorA : public Contactable {
    GAMEOBJECT(Contactable, ContactActorA)
    struct Box {
        glm::vec2 position{};
        float rotation;
        glm::vec2 size{};
    };
public:
    ~ContactActorA() override;

    void start() override;

    void update() override;

    void addBox();

    Transform2D transform{};
    Sprite sprite{};
    Box box{};
#if _DEBUG
private:
    Sprite _box{};
#endif
};

class ContactActorB : public Contactable {
    GAMEOBJECT(Contactable, ContactActorB)
    struct Box {
        glm::vec2 position{};
        float rotation{};
        glm::vec2 size{100,100};
    };
public:
    ~ContactActorB() override;

    void start() override;

    void update() override;

    void addBox();

    Transform2D transform{};
    Sprite sprite{};
    Box box{};
#if _DEBUG
private:
    Sprite _box{};
#endif
};


#endif //ADGAME_CONTACT_ACTOR_HPP
