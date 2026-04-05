#include "contact_actor.hpp"
#include "src/graphics/renderer2d.hpp"
#include "src/physics/physics.hpp"

ContactActorA::~ContactActorA() = default;

void ContactActorA::start() {
    sprite.bindVertex();
#if _DEBUG
    _box.bindVertex();
    _box.material = ResourceLoader::loadMaterial("material/contact_box.mat");
    _box.order = 0xffffffff;
#endif
}

void ContactActorA::update() {
    Renderer2D::submit(&sprite, sprite.order, transform.getModelMatrix());
}

void ContactActorA::addBox() {
    Physics::addBoxA(transform.position + box.position, transform.rotation + box.rotation, box.size, this);
#if _DEBUG
    _box.size = box.size;
    auto boxTrans = Transform2D{};
    boxTrans.position = transform.position + box.position;
    boxTrans.rotation = transform.rotation + box.rotation;
    boxTrans.scale = {1, 1};
    Renderer2D::submit(&_box, _box.order, boxTrans.getModelMatrix());
#endif
}

ContactActorB::~ContactActorB() = default;

void ContactActorB::start() {
    sprite.bindVertex();
#if _DEBUG
    _box.bindVertex();
    _box.material = ResourceLoader::loadMaterial("material/contact_box.mat");
    _box.order = 0xffffffff;
#endif
}

void ContactActorB::update() {
    Renderer2D::submit(&sprite, sprite.order, transform.getModelMatrix());
}

void ContactActorB::addBox() {
    Physics::addBoxB(transform.position + box.position, transform.rotation + box.rotation, box.size, this);
#if _DEBUG
    _box.size = box.size;
    auto boxTrans = Transform2D{};
    boxTrans.position = transform.position + box.position;
    boxTrans.rotation = transform.rotation + box.rotation;
    boxTrans.scale = {1, 1};
    Renderer2D::submit(&_box, _box.order, boxTrans.getModelMatrix());
#endif
}
