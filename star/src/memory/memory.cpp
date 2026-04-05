#include "memory.hpp"

namespace star {
void Memory::deallocate(auto *obj) { delete obj; }
} // namespace star