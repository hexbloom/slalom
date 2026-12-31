#include "core.h"

namespace Game {

void memcpy(void* dst, const void* src, usize len) {
    u8* dstBytes = reinterpret_cast<u8*>(dst);
    const u8* srcBytes = reinterpret_cast<const u8*>(src);
    while (len--) {
        *dstBytes++ = *srcBytes++;
    }
}

void memmove(void* dst, const void* src, usize len) {
    u8* dstBytes = reinterpret_cast<u8*>(dst);
    const u8* srcBytes = reinterpret_cast<const u8*>(src);
    if (dstBytes < srcBytes) {
        while (len--) {
            *dstBytes++ = *srcBytes++;
        }
    } else {
        u8* lastDst = dstBytes + (len - 1);
        const u8* lastSrc = srcBytes + (len - 1);
        while (len--) {
            *lastDst-- = *lastSrc--;
        }
    }
}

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

void* ptrIncrement(void* ptr, usize increment) {
    uptr offset = reinterpret_cast<uptr>(ptr);
    offset += increment;
    return reinterpret_cast<void*>(offset);
}

bool isPowerOfTwo(usize val) {
    return val != 0 && (val & (val - 1)) == 0;
}

}
