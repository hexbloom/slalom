#include "str.h"
#include "core.h"

namespace Game {

namespace {
    template <typename T>
    void strAppendSigned(Str& str, T value) {
        if (value >= 0) {
            strAppend(str, static_cast<unsigned long long>(value)); 
        } else {
            str.append('-');
            // avoid overflowing by casting to uint before negating
            strAppend(str, -static_cast<unsigned long long>(value));
        }
    }
}

constexpr int MAX_CSTR_LEN = 4096;

Str::Str(const char* cStr) {
    // we will not violate the const contract since we set len == capacity
    mData = const_cast<char*>(cStr);
    mCapacity = strlen(cStr, MAX_CSTR_LEN);
    mLen = mCapacity;
}

void Str::append(char c) {
    if (mLen >= mCapacity) {
        return;
    }

    mData[mLen] = c;
    mLen++;
}

void Str::append(const char* cStr) {
    int len = strlen(cStr, MAX_CSTR_LEN);
    if (cStr == nullptr || mLen + len >= mCapacity) {
        return;
    }

    for (int i = 0; i < len; ++i) {
        if (cStr[i] == '\0') {
            return;
        }
        mData[mLen] = cStr[i];
        mLen++;
    }
}

void strAppend(Str& str, char val) {
    str.append(val);
}

void strAppend(Str& str, const char* val) {
    str.append(val);
}

void strAppend(Str& str, bool val) {
    val ? str.append("true") : str.append("false");
}

void strAppend(Str& str, signed char val) {
    strAppendSigned(str, val);
}

void strAppend(Str& str, unsigned char val) {
    strAppend(str, static_cast<unsigned long long>(val));
}

void strAppend(Str& str, short val) {
    strAppendSigned(str, val);
}

void strAppend(Str& str, unsigned short val) {
    strAppend(str, static_cast<unsigned long long>(val));
}

void strAppend(Str& str, int val) {
    strAppendSigned(str, val);
}

void strAppend(Str& str, unsigned int val) {
    strAppend(str, static_cast<unsigned long long>(val));
}

void strAppend(Str& str, long val) {
    strAppendSigned(str, val);
}

void strAppend(Str& str, unsigned long val) {
    strAppend(str, static_cast<unsigned long long>(val));
}

void strAppend(Str& str, long long val) {
    strAppendSigned(str, val);
}

void strAppend(Str& str, unsigned long long val) {
    constexpr int DIGIT_COUNT = 20;
    char digits[DIGIT_COUNT];
    int count = 0;
    do {
        digits[count] = '0' + (val % 10);
        val /= 10;
        count++;
    } while (val != 0);

    while (count > 0) {
        count--;
        str.append(digits[count]);
    }
}

void strAppend(Str& str, const void* val) {
    uptr addr = reinterpret_cast<uptr>(val);
    str.append("0x");

    constexpr char HEX_DIGITS[] = "0123456789ABCDEF";
    constexpr int HEX_DIGIT_COUNT = sizeof(uptr) * 2;
    char digits[HEX_DIGIT_COUNT];
    int count = 0;
    do {
        digits[count] = HEX_DIGITS[addr & 0xF];
        addr >>= 4;
        count++;
    } while (addr != 0);

    while (count > 0) {
        count--;
        str.append(digits[count]);
    }
}

}
