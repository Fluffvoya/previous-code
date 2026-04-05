#include "accompany_actor.hpp"

void AccompanyActor::update() {
    Super::update();
    if (accompanyTransform) {
        transform.position = accompanyTransform->position + offset.position;
        transform.scale = accompanyTransform->scale + offset.scale;
        transform.rotation = accompanyTransform->rotation + offset.rotation;
    }
}
