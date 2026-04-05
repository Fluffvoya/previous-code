#ifndef STAR_LOG_LOG_HPP
#define STAR_LOG_LOG_HPP

#include "modules/def.hpp"
#include "printer.hpp"

namespace star {
enum class Level : int32 {
    INFO = 1 << 0,
    DEBUG = 1 << 1,
    WARN = 1 << 2,
    ERROR = 1 << 3,
    FATAL = 1 << 4,
};

class Log {
  public:
    // information
    static void info(auto &&...args) {
        if (isLevelAble(Level::INFO)) {
            println("\033[37m",std::forward<decltype(args)>(args)...," \033[0m");
        }
    }
    // information for debugging
    static void debug(auto &&...args){
        if (isLevelAble(Level::DEBUG)) {
            println("\033[36m",std::forward<decltype(args)>(args)...," \033[0m");
        }
    }
    // something that may cause wrongs
    static void warn(auto &&...args){
        if (isLevelAble(Level::WARN)) {
            println("\033[33m",std::forward<decltype(args)>(args)...," \033[0m");
        }
    }
    // something that cause wrongs,but it won't make the program break
    static void error(auto &&...args){
        if (isLevelAble(Level::ERROR)) {
            println("\033[31m",std::forward<decltype(args)>(args)...," \033[0m");
        }
    }
    // something that make the program break
    static void fatal(auto &&...args){
        if (isLevelAble(Level::FATAL)) {
            println("\033[1;31m",std::forward<decltype(args)>(args)...," \033[0m");
        }
    }

  private:
    static int _level;
    static bool isLevelAble(Level level);
};
} // namespace star

#endif // STAR_LOG_LOG_HPP
