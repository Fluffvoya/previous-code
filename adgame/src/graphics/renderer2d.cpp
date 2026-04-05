#include "renderer2d.hpp"
#include <tbb/tbb.h>
#include <glm/ext/matrix_clip_space.hpp>

void RenderTarget2D::draw() const {
    if (renderTarget) {
        renderTarget->draw(MVPMatrix);
    }
}

std::vector<RenderTarget2D> Renderer2D::_renderList{};
glm::mat4 Renderer2D::_viewProjectionMat = glm::mat4(1.0);
Camera *Renderer2D::_camera{nullptr};

void Renderer2D::init() {
    // 开启混合
    glEnable(GL_BLEND);
    // 混合函数
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void Renderer2D::submit(Renderable *renderTarget, uint32_t order, glm::mat4 ModelMatrix) {
    _renderList.push_back({renderTarget, order, _viewProjectionMat * ModelMatrix});
}

void Renderer2D::setCamera(Camera *camera) {
    _camera = camera;
}

void Renderer2D::begin() {
    // 若未设置摄像机
    if (_camera) {
        _viewProjectionMat = _camera->getViewProjectionMat();
    } else {
        _viewProjectionMat =
                glm::ortho<float>(-960, 960, -540, 540, -1.0f, 1.0f);
    }
}

void Renderer2D::end() {
    // 多线程排序
    tbb::parallel_sort(_renderList.begin(), _renderList.end(),
                       [](const RenderTarget2D &a, const RenderTarget2D &b) {
                           return a.order < b.order;
                       });
    for (auto &i: _renderList) {
        i.draw();
    }
    _renderList.clear();
}

