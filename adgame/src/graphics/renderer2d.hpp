#ifndef ADGAME_RENDERER2D_HPP
#define ADGAME_RENDERER2D_HPP

#include "glad/glad.h"
#include "renderable.hpp"
#include "src/gameobject/camera.hpp"
#include <vector>

struct RenderTarget2D {
    Renderable *renderTarget;
    uint32_t order;
    glm::mat4 MVPMatrix;

    void draw() const;
};

class Renderer2D {
    friend class Window;

public:
    static void init();

    static void submit(Renderable *renderTarget, uint32_t order,
                       glm::mat4 ModelMatrix = glm::mat4(1));

    static void setCamera(Camera *camera);

    static void begin();

    static void end();

private:
    static std::vector<RenderTarget2D> _renderList;
    static glm::mat4 _viewProjectionMat;
    static Camera *_camera;
};

#endif //ADGAME_RENDERER2D_HPP
