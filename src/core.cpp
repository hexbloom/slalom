#include "core.h"

namespace Game {
    int strlen(const char* str, int maxlen) {
        if (str == nullptr) {
            return 0;
        }

        for (int i = 0; i < maxlen; ++i) {
            if (str[i] == '\0') {
                return i;
            }
        }

        return maxlen;
    }
}
