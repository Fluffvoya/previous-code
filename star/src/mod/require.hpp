#ifndef STAR_MOD_REQUIRE_HPP
#define STAR_MOD_REQUIRE_HPP

#include <array>

namespace star {
class Requirements {
    using Requirement = void (*)();
    static std::array<Requirement, 512> _requirements;
    static size_t _pos;
  public:
    static void addRequirements(Requirement requirement);
    static void init();
};

template <class T> void requireSingle() {
    if (!T::isInitial) {
        Requirements::addRequirements(T::initial);
        T::isInitial = true;
        T::require();
    }
};

template <class... Ts> void require() { (requireSingle<Ts>(), ...); }

} // namespace star

#endif // STAR_MOD_REQUIRE_HPP
