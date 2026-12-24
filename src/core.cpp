#include "core.h"

namespace Game {
    // assumes align is power of two
    usize alignUp(usize val, usize align) {
        return (val + align - 1) & ~(align - 1);
    }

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

    bool strcmp(const char* a, const char* b, int maxlen) {
        if (a == nullptr || b == nullptr) {
            return false;
        }

        for (int i = 0; i < maxlen; ++i) {
            if (a[i] != b[i]) {
                return false;
            }

            if (a[i] == '\0') {
                break;
            }
        }

        return true;
    }
}
