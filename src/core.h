#pragma once

#include "platformTypes.h"

namespace Game {
    int strlen(const char* str, int maxLen);
    bool strcmp(const char* a, const char* b, int maxLen);
    bool isPowerOfTwo(usize val);
}
