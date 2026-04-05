#include "star/ecs/system/sprite_system.hpp"
#include "star/core/event/ecs_event.hpp"
#include "star/function/render/renderer2d.hpp"

namespace star {
void SpriteSystem::entryPoint(const Event &event) {
    auto e1 = EventConvert<AwakeEvent>(event);
    e1->getDispatcher()->subscribeEvent(
        EventType::START_EVENT, [](const Event &e) {
            auto e2 = EventConvert<StartEvent>(e);
            SpriteSystem::onStart(e2->getScene());
        });

    e1->getDispatcher()->subscribeEvent(
        EventType::UPDATE_EVENT, [](const Event &e) {
            auto e2 = EventConvert<UpdateEvent>(e);
            SpriteSystem::onUpdate(e2->getScene());
        });

    e1->getDispatcher()->subscribeEvent(
        EventType::DESTROY_EVENT, [](const Event &e) {
            auto e2 = EventConvert<DestroyEvent>(e);
            SpriteSystem::onDestroy(e2->getScene());
        });
    // 默认情况下会自动绑定实体的transform
    e1->getScene()->viewEach<Sprite>(
        [](Sprite &sprite) { sprite.bindVertex(); });
}

void SpriteSystem::onStart(Scene *scene) {
    // 默认情况下会自动绑定实体的transform
    scene->viewEach<Sprite>([](Sprite &sprite) { sprite.bindVertex(); });
}

void SpriteSystem::onUpdate(Scene *scene) {
    scene->viewEach<Transform2D, Sprite>(
        [](Transform2D &transform, Sprite &sprite) {
            Renderer2D::submit(
                &sprite, sprite.order,
                transform.getModelMatrix() *
                    star::scale(mat4(1.0),
                                vec3{sprite.size.x / 2, sprite.size.y / 2, 1}));
            ;
        });
}

void SpriteSystem::onDestroy(Scene *scene) {}
} // namespace star