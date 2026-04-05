#include "star/core/ecs/scene.hpp"
#include "star/core/event/ecs_event.hpp"
#include <yaml-cpp/yaml.h>

namespace star {
Scene::Scene() { auto a = this->_registry.create(); }

Scene::~Scene() {
    DestroyEvent destroyEvent(this);
    this->_dispatcher.dispatchEvent(EventType::DESTROY_EVENT, destroyEvent);
    for (const auto &p : _entities) {
        _registry.destroy(p.second);
    }
}

void Scene::awake() {
    AwakeEvent awakeEvent(&_dispatcher, this);
    this->_dispatcher.dispatchEvent(EventType::AWAKE_EVENT, awakeEvent);
}

void Scene::start() {
    StartEvent startEvent(this);
    this->_dispatcher.dispatchEvent(EventType::START_EVENT, startEvent);
}

Entity Scene::addEntity(const String &name) {
    auto entity = _registry.create();
    _entities[name] = entity;
    return {this, entity};
}

void Scene::removeEntity(const String &name) {
    auto it = _entities.find(name);
    if (it == _entities.end()) {
        star::Log::warn("Entity {} does not exist.", name);
        return;
    }
    _entities.unsafe_erase(it);
}

bool Scene::hasEntity(const String &name) {
    auto it = _entities.find(name);
    return it != _entities.end();
}

Entity Scene::getEntity(const String &name) {
    auto it = _entities.find(name);
    if (it == _entities.end()) {
        return {};
    }
    return {this, it->second};
}

EventDispatcher &Scene::getDispatcher() { return this->_dispatcher; }

Scene *Scene::createScene() { return new Scene; }

Scene *Scene::createSceneFromFile(StringView path) { return nullptr; }
} // namespace star