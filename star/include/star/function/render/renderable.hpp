#ifndef STAR_RENDERABLE_HPP
#define STAR_RENDERABLE_HPP

#include "star/core/math/linear.hpp"

namespace star {
class STAR_API Renderable {
  public:
    virtual void draw(const mat4 &MVPMatrix) = 0;
};
} // namespace star

#endif // STAR_RENDERABLE_HPP
