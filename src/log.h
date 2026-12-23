#pragma once

namespace Game {
    enum class LogLevel {
        Debug = 0,
        Info = 1,
        Warn = 2,
        Err = 3,
    };

    void logDebug(const char* msg);
    void logInfo(const char* msg);
    void logWarn(const char* msg);
    void logErr(const char* msg);
}
