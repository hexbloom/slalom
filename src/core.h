#pragma once

#include "types.h"

namespace Game {

void memcpy(void* dst, const void* src, usize len);
void memmove(void* dst, const void* src, usize len);
int strlen(const char* str, int maxLen);
bool strcmp(const char* a, const char* b, int maxLen);

template <typename To, typename From>
    requires(sizeof(From) == sizeof(To))
To bitCast(From x) {
    To result;
    memcpy(&result, &x, sizeof(From));
    return result;
}

// assumes power of two
template <typename T>
    requires(IsUnsigned<T>::value)
T alignUp(T x, usize align) {
    usize alignMask = align - 1;
    return static_cast<T>((static_cast<usize>(x) + alignMask) & ~alignMask);
}

void* ptrIncrement(void* ptr, usize increment);
bool isPowerOfTwo(usize val);

}

// required for placement new
inline void* operator new(decltype(sizeof(0)), void* ptr) noexcept {
    return ptr;
}
