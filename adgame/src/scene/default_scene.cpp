#include "default_scene.hpp"
#include "src/gameobject/actor.hpp"
#include "src/gameobject/main_camera2d.hpp"
#include "src/gameobject/map.hpp"
#include "src/gameobject/player.hpp"
#include "src/gameobject/accompany_actor.hpp"

Scene *defaultScene() {
    auto scene = new Scene();
    scene->addGameObject<MainCamera2D>("mainCamera");
    auto &player = scene->addGameObject<Player>("player");
    player.sprite.material = ResourceLoader::loadMaterial("material/steve.mat");
    player.sprite.size = {150, 300};
    player.frameAnimation.addAnimation("steveRun", "animation/steve_run.frameclip");
    player.frameAnimation.setSprite(&player.sprite);
    player.weaponList.sprite.size = {125, 125};
    player.weaponList.sprite.order = 0xffff;
    player.weaponList.center = &player.transform;
    //升到一级
    player.weaponList.levelUp();
    player.red.setSprite(player.sprite);
    player.box.position.y = -50;
    player.box.size = {120, 200};

    auto &box = scene->addGameObject<ContactActorB>("box");
//    box.box.size = {25, 300};
//    box.box.rotation = -45;
    box.transform.position = {200, 0};
    box.sprite.material = ResourceLoader::loadMaterial("material/weapon/diamond_sword.mat");
    box.sprite.size = {100, 100};
    box.tag = "[[Diamond sword]]";

    auto &shade = scene->addGameObject<AccompanyActor>("shade");
    shade.accompanyTransform = &(player.transform);
    shade.offset.position = {0, -150};
    shade.sprite.material = ResourceLoader::loadMaterial("material/shade.mat");
    shade.sprite.size = {75, 32.5};
    shade.sprite.order = 1;
    auto &map = scene->addGameObject<Map>("map");
    map.sprite.material = ResourceLoader::loadMaterial("material/map.mat");
    map.sprite.size = {2160, 1320};
    map.camera = scene->getGameObject<MainCamera2D>("mainCamera");
    map.sprite.order = 0;
    return scene;
}
