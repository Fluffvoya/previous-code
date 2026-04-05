#ifndef STAR_MEMORY_MEMORY_HPP
#define STAR_MEMORY_MEMORY_HPP

#include <cstdlib>
#include <memory>

namespace star {
class Memory {
  public:
    template <class T> static T *allocate(auto &&...args) {
        return new T(std::forward(args)...);
    }
    static void deallocate(auto *obj);
};
} // namespace star

#endif // STAR_MEMORY_MEMORY_HPP
