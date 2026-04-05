#include "actor.hpp"
#include "src/graphics/renderer2d.hpp"

Actor::~Actor() = default;

void Actor::start() {
    sprite.bindVertex();
}

void Actor::update() {
    Renderer2D::submit(&sprite, sprite.order, transform.getModelMatrix());
}

void Actor::destroy() {

}

