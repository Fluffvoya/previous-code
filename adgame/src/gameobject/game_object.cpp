#include "game_object.hpp"

uint64_t GameObject::_idAssigner = 0;

GameObject::GameObject() = default;

GameObject::~GameObject() = default;

void GameObject::start() {}

void GameObject::update() {}

void GameObject::destroy() {}