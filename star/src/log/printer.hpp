#ifndef STAR_PRINTER_HPP
#define STAR_PRINTER_HPP

#include <iostream>

namespace star {
void print(auto &&...args) {
    ((std::cout << std::forward<decltype(args)>(args)), ...);
}

void println(auto &&...args) {
    print(std::forward<decltype(args)>(args)...);
    std::cout << '\n'; // 所有参数后换行
}
} // namespace star

#endif // STAR_PRINTER_HPP
