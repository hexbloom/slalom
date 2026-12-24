#pragma once

#include "str.h"

namespace Game {
    enum class LogLevel {
        Debug = 0,
        Info = 1,
        Warn = 2,
        Err = 3,
    };

    void logStr(LogLevel level, const Str& str);

    template<typename ...Args>
    void logArgs(LogLevel level, const Args& ... args) {
        constexpr int LOG_MAX_LEN = 4096;
        char buf[LOG_MAX_LEN];
        Str str(buf, LOG_MAX_LEN);
        (strAppend(str, args), ...);
        logStr(level, str);
    }

    template<typename ...Args>
    void logDebug(const Args&... args) {
        logArgs(LogLevel::Debug, args...);
    }

    template<typename ...Args>
    void logInfo(const Args&... args) {
        logArgs(LogLevel::Info, args...);
    }

    template<typename ...Args>
    void logWarn(const Args&... args) {
        logArgs(LogLevel::Warn, args...);
    }

    template<typename ...Args>
    void logErr(const Args&... args) {
        logArgs(LogLevel::Err, args...);
    }
}
