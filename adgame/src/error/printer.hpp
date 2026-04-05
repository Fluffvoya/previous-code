#ifndef ADGAME_PRINTER_HPP
#define ADGAME_PRINTER_HPP

#include <iostream>

void print(auto &&...args) {
#ifdef _DEBUG
    (std::cout << ... << args) << '\n';
#endif
}

void eprint(auto &&...args) {

#ifdef _DEBUG
    (std::cerr << ... << args) << '\n';
#endif
}

#endif