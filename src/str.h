#pragma once

#include "core.h"

namespace Game {

class Str
{
public:
    explicit Str(const char* cStr);
    Str(char* data, int capacity) : mData(data), mCapacity(capacity), mLen(0) {}

    void append(char val);
    void append(const char* val);

    void append(bool val);

    template <typename T>
        requires(IsInteger<T>::value)
    void append(T val) {
        if (val >= 0) {
            append(static_cast<u64>(val));
        } else {
            append('-');
            // avoid overflowing by casting to uint before negating
            append(-static_cast<u64>(val));
        }
    }

    void append(u64 val);

    void append(float val);
    void append(double val);

    void append(void* val);

    const char* data() const { return mData; }
    int len() const { return mLen; }
    int capacity() const { return mCapacity; }
private:
    static constexpr double FLOAT_DECIMAL_PRECISION = 1e6;
    static void splitFloat(double val, unsigned long long& integral, unsigned long long& decimal, int& exponent);

    char* mData;
    int mCapacity;
    int mLen;
};

// freestanding append functions allows user code to add append overloads
// exact overloads will take priority over the template
template <typename T>
void strAppend(Str& str, const T& val) {
    str.append(val);
}

}
