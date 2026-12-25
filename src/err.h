#pragma once

#include "str.h"

namespace Game {

constexpr int ERR_MSG_MAX_LEN = 64;

struct Err {
    const char* id;
    char msg[ERR_MSG_MAX_LEN];
};

bool errExists();
bool errExists(const char* id);

void errPush(const Err& err);

template<typename ...Args>
void errPush(const char* id, const Args&... args) {
    Err err;
    err.id = id;

    Str str(err.msg, ERR_MSG_MAX_LEN);
    (strAppend(str, args), ...);
    
    errPush(err);
}

}
