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
    void append(s8 val);
    void append(u8 val);
    void append(s16 val);
    void append(u16 val);
    void append(s32 val);
    void append(u32 val);
    void append(s64 val);
    void append(u64 val);
    void append(float val);
    void append(double val);
    void append(void* val);

    const char* data() const { return mData; }
    int len() const { return mLen; }
    int capacity() const { return mCapacity; }
private:
    template <typename T>
    void appendSigned(T value) {
        if (value >= 0) {
            append(static_cast<unsigned long long>(value)); 
        } else {
            append('-');
            // avoid overflowing by casting to uint before negating
            append(-static_cast<unsigned long long>(value));
        }
    }

    static void splitFloat(double val, unsigned long long& integral, unsigned long long& decimal, int& exponent);

    char* mData;
    int mCapacity;
    int mLen;
};

// freestanding append functions allows user code to add append overrides
void strAppend(Str& str, char val);
void strAppend(Str& str, const char* val);

void strAppend(Str& str, bool val);

void strAppend(Str& str, s8 val);
void strAppend(Str& str, u8 val);

void strAppend(Str& str, s16 val);
void strAppend(Str& str, u16 val);

void strAppend(Str& str, s32 val);
void strAppend(Str& str, u32 val);

void strAppend(Str& str, s64 val);
void strAppend(Str& str, u64 val);

void strAppend(Str& str, float val);
void strAppend(Str& str, double val);

void strAppend(Str& str, const void* val);

}
