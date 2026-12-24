#include "log.h"
#include "platform.h"

namespace Game {
    void logStr(LogLevel level, const Str& str) {
        platformLog(level, str.data(), str.len());
    }
}
