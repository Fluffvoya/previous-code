#ifndef STAR_SCENE_DATA_HPP
#define STAR_SCENE_DATA_HPP

#include "star/core/ecs/scene.hpp"
#include "star/core/game.hpp"
#include "star/ecs/component/component.hpp"
#include "yaml-cpp/yaml.h"
#include <string>
#include <vector>

struct ComponentData {
    bool isOpen = true;
    star::Component *component{};
};

struct EntityData {
    EntityData();
    EntityData(const std::string &name, const star::Entity &entity);
    star::Entity entity;
    std::string name;
    std::unordered_map<std::string, ComponentData> components;
    star::Component *addComponent(const std::string &component);
    YAML::Node serialize() const;
    static EntityData loadFromNode(star::Scene &scene, YAML::Node &node);
};

struct Folder {
    bool isOpen = false;
    std::vector<EntityData> entities{};
};

class SceneData {
    friend class Hierarchy;

  public:
    SceneData();
    explicit SceneData(std::string name);

    star::Scene &getScene() { return _scene; }

    EntityData &addEntity(const std::string &folder, const std::string &entity,
                          uint32_t index = 0);
    void removeEntity(const std::string &folder, size_t index);

    void addFolder(const std::string &name);

    YAML::Node serialize() const;
    void writeToFile(const char *path) const;
    void loadFromNode(YAML::Node &node);
    void loadFromFile(const char *path);
    auto &getFolders() { return _folders; };

  private:
    std::string _name{};
    star::Scene _scene{};
    std::unordered_map<std::string, Folder> _folders{};
};

struct SceneDataManager {
    std::unordered_map<std::string, SceneData> scenes{};
    SceneData *activeScene{};
    void
    bindToGame(star::HashMap<star::String, star::CreateSceneFunc> *gameScenes);
};

#endif // STAR_SCENE_DATA_HPP
