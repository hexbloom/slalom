#pragma once

#include "str.h"

namespace Game {
    bool errExists();
    bool errExists(const char* id);

    void errPush(const char* id, const Str& msg);

    template<typename ...Args>
    void errPush(const char* id, const Args&... args) {
        constexpr int ERR_MSG_MAX_LEN = 4096;
        char buf[ERR_MSG_MAX_LEN];
        Str msg(buf, ERR_MSG_MAX_LEN);
        (strAppend(msg, args), ...);
        errPush(id, msg);
    }
}
