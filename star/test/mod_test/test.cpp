#include "modules/mod.hpp"
#include <iostream>

STAR_MODULE(A)
std::cout << "A" << std::endl;
STAR_MODULE_END
STAR_MODULE_IMPLY(A)

STAR_MODULE_REQUIRE(B, A)
std::cout << "B" << std::endl;
STAR_MODULE_END
STAR_MODULE_IMPLY(B)

STAR_MODULE_REQUIRE(C, B)
std::cout << "C" << std::endl;
STAR_MODULE_END
STAR_MODULE_IMPLY(C)

STAR_MODULE_REQUIRE(D, C)
std::cout << "D" << std::endl;
STAR_MODULE_END
STAR_MODULE_IMPLY(D)

int main() {
    star::require<D>();
    star::require<D>();
    star::require<D>();
    star::Requirements::init();
}