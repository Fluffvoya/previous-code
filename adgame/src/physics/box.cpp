#include "box.hpp"
#include <array>

bool operator&&(const Box &a, const Box &b) {
    const float epsilon = 1e-5f;
    const float a_hw = a.size.x * 0.5f;
    const float a_hh = a.size.y * 0.5f;
    const float b_hw = b.size.x * 0.5f;
    const float b_hh = b.size.y * 0.5f;

    const float cosA = std::cos(a.rotation);
    const float sinA = std::sin(a.rotation);
    const glm::vec2 aXAxis(cosA, sinA);
    const glm::vec2 aYAxis(-sinA, cosA);

    const float cosB = std::cos(b.rotation);
    const float sinB = std::sin(b.rotation);
    const glm::vec2 bXAxis(cosB, sinB);
    const glm::vec2 bYAxis(-sinB, cosB);

    const std::array<glm::vec2, 4> axes = {aXAxis, aYAxis, bXAxis, bYAxis};

    for (const auto& axis : axes) {
        const float aProjCenter = glm::dot(a.position, axis);
        const float aProjExtent = a_hw * std::abs(glm::dot(aXAxis, axis))
                                  + a_hh * std::abs(glm::dot(aYAxis, axis));
        const float aMin = aProjCenter - aProjExtent;
        const float aMax = aProjCenter + aProjExtent;

        const float bProjCenter = glm::dot(b.position, axis);
        const float bProjExtent = b_hw * std::abs(glm::dot(bXAxis, axis))
                                  + b_hh * std::abs(glm::dot(bYAxis, axis));
        const float bMin = bProjCenter - bProjExtent;
        const float bMax = bProjCenter + bProjExtent;

        // 加入容差比较
        if (aMax + epsilon < bMin - epsilon || bMax + epsilon < aMin - epsilon) {
            return false;
        }
    }
    return true;
}