#include "scene_data.hpp"
#include "star/tool/class_db.hpp"
#include <fstream>

EntityData::EntityData() = default;

EntityData::EntityData(const std::string &name, const star::Entity &entity) {
    this->name = name;
    this->entity = entity;
}

star::Component *EntityData::addComponent(const std::string &component) {
    auto it = components.find(component);
    if (it != components.end()) {
        star::Log::warn("Entity {} already has {} component", name, component);
        return it->second.component;
    }
    components[component].component = static_cast<star::Component *>(
        star::ClassDB::addComponent[component](entity));
    return components[component].component;
}

YAML::Node EntityData::serialize() const {
    YAML::Node node;
    node["name"] = name;
    for (auto &[k, v] : components) {
        YAML::Node componentNode;
        componentNode["type"] = k;
        componentNode["isOpen"] = v.isOpen;
        YAML::Node data;
        star::ClassDB::componentSerialize[k](v.component, data);
        componentNode["data"] = data;
        node["components"].push_back(componentNode);
    }
    return node;
}

EntityData EntityData::loadFromNode(star::Scene &scene, YAML::Node &node) {
    EntityData data;
    if (node["name"]) {
        data.name = node["name"].as<std::string>();
    }
    data.entity = scene.addEntity(data.name);
    if (node["components"]) {
        for (auto item : node["components"]) {
            auto com =
                star::ClassDB::addComponent[item["type"].as<std::string>()](
                    data.entity);
            bool isOpen = item["isOpen"].as<bool>();
            star::ClassDB::componentDeserialize[item["type"].as<std::string>()](
                com, item["data"]);
            data.components[item["type"].as<std::string>()] = {
                isOpen, (star::Component *)com};
        }
    }
    return data;
}

SceneData::SceneData() = default;

SceneData::SceneData(std::string name) : _name(std::move(name)) {}

EntityData &SceneData::addEntity(const std::string &folder,
                                 const std::string &entity, uint32_t index) {
    for (auto &[k, v] : _folders) {
        size_t i = 0;
        for (; i < v.entities.size(); i++) {
            if (v.entities[i].name == entity) {
                break;
            }
        }
        if (i < v.entities.size()) {
            if (index <= 0) {
                index++;
                return addEntity(folder, entity + std::to_string(index), index);
            } else {
                index++;
                auto x = static_cast<uint32_t>(std::log10(index)) + 1;
                auto str = entity;
                if (x > str.length()) {
                    // 如果 x 大于字符串长度
                    str = "";
                }
                // 从字符串末尾删除 x 个字符
                str.erase(str.length() - x);
                return addEntity(folder, str + std::to_string(index), index);
            }
        }
    }
    return _folders[folder].entities.emplace_back(entity,
                                                  _scene.addEntity(entity));
}

void SceneData::removeEntity(const std::string &folder, size_t index) {
    auto it = _folders.find(folder);
    if (it == _folders.end()) {
        star::Log::warn("Folder {} does not exist.", folder);
        return;
    }
    if (index >= it->second.entities.size()) {
        star::Log::warn("Out of folder {}'s range.", folder);
        return;
    }
    _scene.removeEntity(it->second.entities[index].name);
    auto removeIt =
        it->second.entities.begin() +
        static_cast<std::vector<EntityData>::difference_type>(index);
    it->second.entities.erase(removeIt);
}

void SceneData::addFolder(const std::string &name) {
    auto it = _folders.find(name);
    if (it != _folders.end()) {
        star::Log::warn("Folder {} already exists.", name);
        return;
    }
    _folders[name] = {};
}

YAML::Node SceneData::serialize() const {
    YAML::Node node;
    node["name"] = _name;
    for (const auto &[k, v] : _folders) {
        YAML::Node folderNode;
        folderNode["name"] = k;
        folderNode["isOpen"] = v.isOpen;
        for (const auto &item : v.entities) {
            folderNode["entities"].push_back(item.serialize());
        }
        node["folders"].push_back(folderNode);
    }
    return node;
}

void SceneData::writeToFile(const char *path) const {
    auto node = serialize();
    std::ofstream out(path);
    out << node;
    out.close();
}

void SceneData::loadFromNode(YAML::Node &node) {
    if (node["name"]) {
        _name = node["name"].as<std::string>();
    }
    if (node["folders"]) {
        for (auto item : node["folders"]) {
            auto &folder = _folders[item["name"].as<std::string>()];
            folder.isOpen = item["isOpen"].as<bool>();
            for (auto item1 : item["entities"]) {
                folder.entities.push_back(
                    EntityData::loadFromNode(_scene, item1));
            }
        }
    }
}

void SceneData::loadFromFile(const char *path) {
    auto node = YAML::LoadFile(path);
    loadFromNode(node);
}

void SceneDataManager::bindToGame(
    star::HashMap<star::String, star::CreateSceneFunc> *gameScenes) {
    if (!gameScenes) {
        return;
    }
    auto &gameScenesRef = *gameScenes;
    for (auto &[k, v] : scenes) {
        gameScenesRef[k] = [&]() {
            auto ptr = new star::Scene;
            for (auto &[k1, v1] : v.getFolders()) {
                for (auto &item : v1.entities) {
                    auto entity = ptr->addEntity(item.name);
                    for (auto &[comType, comData] : item.components) {
                        auto com = star::ClassDB::addComponent[comType](entity);
                        star::ClassDB::copyComponent[comType](comData.component,
                                                              com);
                    }
                }
            }
            return new star::Scene;
        };
    }
}
