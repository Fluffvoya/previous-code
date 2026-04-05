#include "scene.hpp"

Scene::Scene() = default;

Scene::~Scene() {
    destroy();
    for (auto &[k, v]: _objectIdIndex) {
        delete v;
        v = nullptr;
    }
}

void Scene::start() {
    for (auto [k, v]: _objectIdIndex) {
        v->start();
    }
}

void Scene::update() {
    for (auto [k, v]: _objectIdIndex) {
        v->update();
    }
}

void Scene::destroy() {
    for (auto [k, v]: _objectIdIndex) {
        v->destroy();
    }
}

void Scene::removeObject(const std::string &name) {
    auto iter = _objects.find(name);
    if (iter == _objects.end()) {
        eprint("Can not find object:", name);
        return;
    }
    iter->second->destroy();
    _objectIdIndex.erase(iter->second->id);
    delete iter->second;
    _objects.erase(iter);
}

void Scene::removeObject(uint64_t id) {
    auto iter = _objectIdIndex.find(id);
    if (iter == _objectIdIndex.end()) {
        eprint("Can not find object:", id);
        return;
    }
    iter->second->destroy();
    auto i = _objects.begin();
    for (; i != _objects.end(); i++) {
        if (i->second->id == id) {
            break;
        }
    }
    _objects.erase(i);
    delete iter->second;
    _objectIdIndex.erase(iter);
}
