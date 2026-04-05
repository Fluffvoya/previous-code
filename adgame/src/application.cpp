#include "application.hpp"
#include "src/graphics/shader_library.hpp"
#include "src/graphics/material.hpp"
#include "src/component/sprite.hpp"
#include "src/graphics/renderer2d.hpp"
#include "src/gameobject/game.hpp"
#include "src/window/time.hpp"
#include "src/physics/physics.hpp"
#include "src/gameobject/contact_actor.hpp"

Application::Application(const char *name, int w, int h, const std::string &sceneName, FuncPtr<Scene *> scene) {
    window = new Window(name, w, h);
    ResourceLoader::load();
    ShaderLibrary::init();
    Renderer2D::init();
    Game::init();
    Physics::init();
    //创建默认场景
    Game::addScene(sceneName, scene());
    Game::setActiveScene(sceneName);
    Time::setTargetFPS(240);
}

Application::~Application() {
    Game::destroy();
    ResourceLoader::unload();
    delete window;
}

void Application::run() {
    while (!window->isQuit()) {
        Time::begin();
        window->pollEvent();
        Physics::run(1.f / 60.f);
        Renderer2D::begin();
        if (Game::getActiveScene()) {
            Game::getActiveScene()->update();
            auto box = Game::getActiveScene()->getGameObject<ContactActorB>("box");
            box->addBox();
//            box->transform.rotation += 45 * Time::getDeltaTime();
        }
        Renderer2D::end();
        window->swap();
        window->clear();
        Time::end();
    }
}