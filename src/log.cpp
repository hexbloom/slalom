#include "log.h"
#include "platform.h"

namespace Game {
    void logDebug(const char* msg) {
        platformLog(LogLevel::Debug, msg);
    }

    void logInfo(const char* msg) {
        platformLog(LogLevel::Info, msg);
    }

    void logWarn(const char* msg) {
        platformLog(LogLevel::Warn, msg);
    }

    void logErr(const char* msg) {
        platformLog(LogLevel::Err, msg);
    }
}
