#include "star/core/memory/allocator.hpp"
#include <cstdlib>

namespace star {
void *Allocator::malloc(size_t size) { return ::malloc(size); }
void Allocator::free(void *ptr) { ::free(ptr); }
} // namespace star