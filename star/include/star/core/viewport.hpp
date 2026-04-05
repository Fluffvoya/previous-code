#ifndef STAR_VIEWPORT_HPP
#define STAR_VIEWPORT_HPP

#include "star/core/math/linear.hpp"

namespace star {
class Viewport {
  public:
    void setAspect(float aspect) { _aspect = aspect; }
    float getAspect() const { return _aspect; }
    ivec4 getViewport(const ivec2 &windowSize) const;

  private:
    float _aspect = (16.0f / 9.0f);
};
} // namespace star

#endif // STAR_VIEWPORT_HPP
