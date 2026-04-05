#include "star/function/render/renderer2d.hpp"
#include <tbb/tbb.h>

namespace star {
void RenderTarget2D::draw() const {
    if (renderTarget) {
        renderTarget->draw(MVPMatrix);
    }
}

Camera *Renderer2D::_camera{};
AtomicArray<RenderTarget2D, 2048> Renderer2D::_renderList;
mat4 Renderer2D::_viewProjectionMat = mat4(1.0);

void Renderer2D::init(Camera *camera) {
    // 开启混合
    glEnable(GL_BLEND);
    // 混合函数
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    _camera = camera;
}

void Renderer2D::submit(Renderable *renderTarget, uint32_t order,
                        mat4 ModelMatrix) {
    _renderList.push({renderTarget, order, _viewProjectionMat * ModelMatrix});
}

void Renderer2D::begin() {
    if (_camera) {
        _viewProjectionMat = _camera->getViewProjectionMat();
    } else {
        _viewProjectionMat =
            star::ortho<float>(-960, 960, -540, 540, -1.0f, 1.0f);
    }
}

void Renderer2D::end() {
    auto end =
        _renderList.begin() + static_cast<int64_t>(_renderList.get_pos());
    // 多线程排序
    tbb::parallel_sort(_renderList.begin(), end,
                       [](const RenderTarget2D &a, const RenderTarget2D &b) {
                           return a.order < b.order;
                       });
    for (int i = 0; i < _renderList.get_pos(); i++) {
        _renderList[i].draw();
    }
    _renderList.clear();
}
} // namespace star