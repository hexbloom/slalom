#pragma once

namespace Game {
    struct Err {
        const char* id;
        const char* msg;
    };

    bool errExists();
    bool errExists(const char* id);
    void errPush(const char* id, const char* msg);
}
