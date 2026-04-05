#ifndef STAR_TRANSFORM3D_HPP
#define STAR_TRANSFORM3D_HPP

#include "star/core/math/linear.hpp"
#include "star/ecs/component/component.hpp"

namespace star {
struct STAR_API Transform3D : public Component {
    vec3 position{};
    vec3 rotation{};
    vec3 scale{};
    static void starBindFunc();
};
} // namespace star

#endif // STAR_TRANSFORM3D_HPP
