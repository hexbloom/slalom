#include "log.h"
#include "platform.h"

namespace Game {
    void logDebug(const char* msg) {
        logPlatform(LogLevel::Debug, msg);
    }

    void logInfo(const char* msg) {
        logPlatform(LogLevel::Info, msg);
    }

    void logWarn(const char* msg) {
        logPlatform(LogLevel::Warn, msg);
    }

    void logErr(const char* msg) {
        logPlatform(LogLevel::Err, msg);
    }
}
