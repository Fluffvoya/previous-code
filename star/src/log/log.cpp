#include "log.hpp"

namespace star {
int32 Log::_level =
    static_cast<int32>(Level::INFO) | static_cast<int32>(Level::DEBUG) |
    static_cast<int32>(Level::WARN) | static_cast<int32>(Level::ERROR) |
    static_cast<int32>(Level::FATAL);

bool Log::isLevelAble( Level level) {
    return (_level&static_cast<int32>(level))!=0;
}
} // namespace star