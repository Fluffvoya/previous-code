#include "modules/log.hpp"

void printerTest() {
    star::println("--------------printer test begin----------------------");
    int a = 1;
    star::println("hello", a, "world");
    star::print("hello", "world");
    star::print('\n');
    star::println("--------------printer test end------------------------");
}

void logTest() {
    star::Log::info("information");
    star::Log::debug("debug");
    star::Log::warn("warn");
    star::Log::error("error");
    star::Log::fatal("fatal error");
}

int main() {
    printerTest();
    logTest();
    return 0;
}