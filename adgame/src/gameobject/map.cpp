#include "map.hpp"
#include "src/graphics/renderer2d.hpp"

Map::Map() = default;

Map::Map(Camera2D *camera) : camera(camera) {}

void Map::start() {
    Super::start();
}

void Map::update() {
    Super::update();
    if (camera) {
        if (camera->transform.position.x - transform.position.x >= 120 ||
            camera->transform.position.x - transform.position.x <= -120) {
            transform.position.x = camera->transform.position.x;
        }
        if (camera->transform.position.y - transform.position.y >= 120 ||
            camera->transform.position.y - transform.position.y <= -120) {
            transform.position.y = camera->transform.position.y;
        }
    }
}
