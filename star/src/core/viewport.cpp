#include "star/core/viewport.hpp"

namespace star {
ivec4 Viewport::getViewport(const ivec2 &windowSize) const {
    // 计算窗口的长宽比
    float windowAspect =
        static_cast<float>(windowSize.x) / static_cast<float>(windowSize.y);

    int viewportWidth, viewportHeight;
    int xOffset = 0, yOffset = 0;

    if (windowAspect > _aspect) {
        // 窗口宽度过大
        viewportHeight = windowSize.y;
        viewportWidth =
            static_cast<int>(static_cast<float>(viewportHeight) * _aspect);
        xOffset = (windowSize.x - viewportWidth) / 2;
    } else {
        // 窗口高度过大
        viewportWidth = windowSize.x;
        viewportHeight =
            static_cast<int>(static_cast<float>(viewportWidth) / _aspect);
        yOffset = (windowSize.y - viewportHeight) / 2;
    }
    return {xOffset, yOffset, viewportWidth, viewportHeight};
}
} // namespace star