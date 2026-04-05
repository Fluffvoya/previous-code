#include "game.hpp"

std::unordered_map<std::string, Scene *> Game::_sceneList;
Scene *Game::_activeScene;

void Game::init() {}

void Game::destroy() {
    for (auto &[k, v]: _sceneList) {
        delete v;
        v = nullptr;
    }
}

void Game::addScene(const std::string &name, Scene *scene) {
    auto iter = _sceneList.find(name);
    if (iter != _sceneList.end()) {
        delete iter->second;
    }
    _sceneList[name] = scene;
}

Scene *Game::getScene(const std::string &name) {
    auto iter = _sceneList.find(name);
    if (iter == _sceneList.end()) {
        eprint("Can not find scene:", name);
        return nullptr;
    }
    return iter->second;
}

void Game::removeScene(const std::string &name) {
    auto iter = _sceneList.find(name);
    if (iter == _sceneList.end()) {
        eprint("Can not find scene:", name);
        return;
    }
    iter->second->destroy();
    delete iter->second;
    _sceneList.erase(iter);
}

void Game::setActiveScene(const std::string &name) {
    auto iter = _sceneList.find(name);
    if (iter == _sceneList.end()) {
        eprint("Can not find scene:", name);
        return;
    }
    if (!iter->second) {
        eprint("Scene ", name, " is unavailable.");
        return;
    }
    _activeScene = iter->second;
}

Scene *Game::getActiveScene() {
    return _activeScene;
}