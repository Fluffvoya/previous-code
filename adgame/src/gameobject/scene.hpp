#ifndef ADGAME_SCENE_HPP
#define ADGAME_SCENE_HPP

#include "game_object.hpp"
#include "src/error/printer.hpp"
#include <unordered_map>

class Scene {
public:
    Scene();

    ~Scene();

    template<class T, class ...Args>
    T &addGameObject(const std::string &name, Args &&...args) {
        auto iter = _objects.find(name);
        if (iter != _objects.end()) {
            delete iter->second;
        }
        T *obj = new T(std::forward<Args>(args)...);
        _objects[name] = obj;
        _objectIdIndex[obj->id] = obj;
        obj->start();
        return *obj;
    }

    template<class T>
    T *getGameObject(const std::string &name) {
        auto iter = _objects.find(name);
        if (iter == _objects.end()) {
            eprint("Can not find object:", name);
            return nullptr;
        }
        return static_cast<T *>(iter->second);
    }

    template<class T>
    T *getGameObject(uint64_t id) {
        auto iter = _objectIdIndex.find(id);
        if (iter == _objectIdIndex.end()) {
            eprint("Can not find object:", id);
            return nullptr;
        }
        return static_cast<T *>(iter->second);
    }

    void removeObject(const std::string &name);

    void removeObject(uint64_t id);

    void start();

    void update();

    void destroy();

private:
    std::unordered_map<std::string, GameObject *> _objects{};
    std::unordered_map<uint64_t, GameObject *> _objectIdIndex{};
};

#endif //ADGAME_SCENE_HPP
