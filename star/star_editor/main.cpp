#include "star/star.hpp"
//
#include "data/scene_data.hpp"
#include "elements/detail.hpp"
#include "elements/hierarchy.hpp"
#include "elements/menubar.hpp"
#include "elements/scene_view.hpp"
#include <fstream>

using namespace star;

int main(int argc, char **argv) {
    Log::init("StarEditor");
    std::unique_ptr<Window> window(
        new WindowsWindow("StarEditor", 1280, 720, nullptr));
    OpenGLContext context(window.get());
    star::Path::init("D:/program/star/");

    ImGUI::init(window.get());
    ImGUI::menuBarFunc = menubar;

    star::Framebuffer framebuffer({1280, 720});
    star::Transform2D cameraTransform;
    star::Camera2D camera;
    camera.transform = &cameraTransform;
    camera.viewport = {1920, 1080};

    window->setCamera(&camera);
    window->setVSync(1);

    SceneData data("scene1");
    star::DefaultBind::starBindFunc();
    data.loadFromFile("./out.put");
    Detail detail{};
    Hierarchy hierarchy{&detail};
    ivec4 viewport;
    vec2 framebufferSize = framebuffer.getSize();
    SceneView sceneView{&framebuffer, &framebufferSize, &camera, &viewport};
    while (!window->shouldClose()) {
        glfwPollEvents();
        context.swapBuffer();
        window->clear();

        framebuffer.bind();
        glViewport(viewport.x, viewport.y, viewport.z, viewport.w);
        glClear(GL_COLOR_BUFFER_BIT);
        framebuffer.unbind();

        ImGUI::begin();

        sceneView.draw();
        hierarchy.draw(&data);
        detail.draw();

        ImGUI::end();
    }
    ImGUI::close();
    DestroyEvent destroyEvent(&data.getScene());
    Collector::garbageCollect();
    data.writeToFile("out.put");
    return 0;
}
