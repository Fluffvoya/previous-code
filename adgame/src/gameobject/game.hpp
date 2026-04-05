#ifndef ADGAME_GAME_HPP
#define ADGAME_GAME_HPP

#include <unordered_map>
#include <string>
#include "scene.hpp"

class Game {
public:
    static void init();

    static void destroy();

    static void addScene(const std::string &name,Scene*scene);

    static Scene *getScene(const std::string &name);

    static void removeScene(const std::string &name);

    static void setActiveScene(const std::string &name);

    static Scene *getActiveScene();

private:
    static std::unordered_map<std::string, Scene *> _sceneList;
    static Scene *_activeScene;
};

#endif //ADGAME_GAME_HPP
