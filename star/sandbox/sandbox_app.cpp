#include "star/star.hpp"

using namespace star;
int main() {
    Log::init("");
    //    Scene scene;
    //    Camera2D camera;
    Window *window = new WindowsWindow("sandbox", 600, 800);
    //    Renderer2D::init(&camera);
    //    auto entity = scene.addEntity("");
    //    auto &sprite = entity.addComponent<Sprite>();
    //    sprite.material->texture=
    //    SpriteSystem::onStart(&scene);
    OpenGLContext context(window);
    window->setBGColor({1, 1, 1, 1});
    while (window->shouldClose()) {
        window->clear();
        context.swapBuffer();
        //        Renderer2D::begin();
        //        Renderer2D::end();
    }
    delete window;
}