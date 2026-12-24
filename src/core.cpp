#include "core.h"

namespace Game {
    int strlen(const char* str, int maxLen) {
        if (str == nullptr || maxLen <= 0) {
            return 0;
        }

        for (int i = 0; i < maxLen; ++i) {
            if (str[i] == '\0') {
                return i;
            }
        }

        return maxLen;
    }

    bool strcmp(const char* a, const char* b, int maxLen) {
        if (a == nullptr || b == nullptr || maxLen <= 0) {
            return false;
        }

        for (int i = 0; i < maxLen; ++i) {
            if (a[i] != b[i]) {
                return false;
            }

            if (a[i] == '\0') {
                break;
            }
        }

        return true;
    }

    bool isPowerOfTwo(usize val) {
        return (val & (val - 1)) == 0;
    }
}
