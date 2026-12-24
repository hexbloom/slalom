#pragma once

#include "platformTypes.h"

namespace Game {
    usize alignUp(usize value, usize align);
    int strlen(const char* str, int maxlen);
    bool strcmp(const char* a, const char* b, int maxlen);
    bool isPowerOfTwo(usize val);
}
