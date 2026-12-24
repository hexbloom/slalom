#include "err.h"
#include "core.h"
#include "log.h"

namespace Game {
    constexpr int ERR_CAPACITY = 16;
    static Err sErrData[ERR_CAPACITY];
    static int sErrCount = 0;

    bool errExists() {
        return sErrCount > 0;
    }

    bool errExists(const char* id) {
        constexpr int ERR_ID_MAX_LEN = 64;
        for (int i = 0; i < sErrCount; ++i) {
            if (strcmp(id, sErrData[i].id, ERR_ID_MAX_LEN)) {
                return true;
            }
        }
        return false;
    }

    void errPush(const char* id, const char* msg) {
        logErr(msg);

        if (sErrCount >= ERR_CAPACITY) {
            logWarn("exceeded err capacity");
            return;
        }
        sErrData[sErrCount] = { id, msg };
        sErrCount++; 
    }
}
