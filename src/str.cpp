#include "str.h"
#include "core.h"

namespace Game {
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

    void strAppend(Str& str, char c) {
        str.append(c);
    }

    void strAppend(Str& str, const char* cStr) {
        str.append(cStr);
    }
}
