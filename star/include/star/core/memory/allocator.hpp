#ifndef STAR_ALLOCATOR_HPP
#define STAR_ALLOCATOR_HPP

#include <utility>

namespace star {
class Allocator {
  public:
    template <class T> static T *newObj(auto &&...args) {
        return new T(std::forward<decltype(args)>(args)...);
    }
    template <class T> static void deleteObj(T *ptr) { delete ptr; }
    template <class T> static T *newArr(size_t size, auto &&...args) {
        return new T[size](std::forward<decltype(args)>(args)...);
    }
    template <class T> static void deleteArr(T *ptr) { delete[] ptr; }
    static void *malloc(size_t size);
    static void free(void *ptr);
};
} // namespace star

#endif // STAR_ALLOCATOR_HPP