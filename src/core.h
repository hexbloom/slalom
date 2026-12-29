#pragma once

#include "types.h"

namespace Game {

void memcpy(void* dst, const void* src, usize len);
int strlen(const char* str, int maxLen);
bool strcmp(const char* a, const char* b, int maxLen);
bool isPowerOfTwo(usize val);

template <typename To, typename From>
    requires(sizeof(From) == sizeof(To))
To bitCast(From x) {
    To result;
    memcpy(&result, &x, sizeof(From));
    return result;
}

}
