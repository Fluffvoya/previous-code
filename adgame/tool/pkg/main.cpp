#include <iostream>
#include "pack.hpp"

int main(int argc, char **argv) {
    if (argc == 1) {
        std::cerr << "Missing parameter." << std::endl;
        return 0;
    } else if (argc == 2) {
        pack(argv[1], "pkg");
    }else{
        pack(argv[1], argv[2]);
    }
    return 0;
}