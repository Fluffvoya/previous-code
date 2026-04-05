#include "require.hpp"

#include <iostream>
#include <ranges>

namespace star {
std::array<Requirements::Requirement, 512> Requirements::_requirements{};
size_t Requirements::_pos = 0;

void Requirements::addRequirements(Requirements::Requirement requirement) {
    if (_pos >= _requirements.size()) {
        std::cout << "\033[1;31mFatal[Mod][0]:The number of modules is out of "
                     "range.\033[0m"
                  << std::endl;
        return;
    }
    _requirements[_pos++] = requirement;
}

void Requirements::init() {
    for (auto &requirement : std::ranges::reverse_view(_requirements)) {
        if (requirement) {
            requirement();
        }
    }
}
} // namespace star