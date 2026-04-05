#include "star/core/event/ecs_event.hpp"

namespace star {
EcsEvent::EcsEvent() = default;

AwakeEvent::AwakeEvent() = default;
AwakeEvent::AwakeEvent(EventDispatcher *dispatcher, Scene *scene)
    : _dispatcher(dispatcher), EcsEvent(scene) {}
AwakeEvent::~AwakeEvent() = default;
EventType AwakeEvent::getType() const { return EventType::AWAKE_EVENT; }
EventDispatcher *AwakeEvent::getDispatcher() { return _dispatcher; }

StartEvent::StartEvent() = default;
StartEvent::StartEvent(Scene *scene) : EcsEvent(scene) {}
StartEvent::~StartEvent() = default;
EventType StartEvent::getType() const { return EventType::START_EVENT; }

UpdateEvent::UpdateEvent() = default;
UpdateEvent::UpdateEvent(Scene *scene) : EcsEvent(scene) {}
UpdateEvent::~UpdateEvent() = default;
EventType UpdateEvent::getType() const { return EventType::UPDATE_EVENT; }

DestroyEvent::DestroyEvent() = default;
DestroyEvent::DestroyEvent(Scene *scene) : EcsEvent(scene) {}
DestroyEvent::~DestroyEvent() = default;
EventType DestroyEvent::getType() const { return EventType::DESTROY_EVENT; }

EcsEvent::EcsEvent(Scene *scene) : _scene(scene) {}
EcsEvent::~EcsEvent() = default;
EventType EcsEvent::getType() const { return EventType::UNKNOWN; }
Scene *EcsEvent::getScene() const { return _scene; }
} // namespace star