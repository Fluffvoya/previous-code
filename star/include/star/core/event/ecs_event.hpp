#ifndef STAR_ECS_EVENT_HPP
#define STAR_ECS_EVENT_HPP

#include "star/core/ecs/scene.hpp"
#include "star/core/event/event.hpp"

namespace star {
class STAR_API EcsEvent : public Event {
  public:
    explicit EcsEvent(Scene *scene);
    EcsEvent();
    ~EcsEvent() override;
    EventType getType() const override;
    Scene *getScene() const;

  private:
    Scene *_scene{};
};

class STAR_API AwakeEvent : public EcsEvent {
  public:
    AwakeEvent();
    AwakeEvent(EventDispatcher *dispatcher, Scene *scene);
    ~AwakeEvent() override;
    EventType getType() const override;
    EventDispatcher *getDispatcher();

  private:
    EventDispatcher *_dispatcher{};
};

class STAR_API StartEvent : public EcsEvent {
  public:
    StartEvent();
    explicit StartEvent(Scene *scene);
    ~StartEvent() override;
    EventType getType() const override;
};

class STAR_API UpdateEvent : public EcsEvent {
  public:
    UpdateEvent();
    explicit UpdateEvent(Scene *scene);
    ~UpdateEvent() override;
    EventType getType() const override;
};

class STAR_API DestroyEvent : public EcsEvent {
  public:
    DestroyEvent();
    explicit DestroyEvent(Scene *scene);
    ~DestroyEvent() override;
    EventType getType() const override;
};
} // namespace star

#endif // STAR_ECS_EVENT_HPP
