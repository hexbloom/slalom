#pragma once

namespace Game {

class Str
{
public:
    explicit Str(const char* cStr);
    Str(char* data, int capacity) : mData(data), mCapacity(capacity), mLen(0) {}

    void append(char c);
    void append(const char* cStr);

    const char* data() const { return mData; }
    int len() const { return mLen; }
    int capacity() const { return mCapacity; }
private:
    char* mData;
    int mCapacity;
    int mLen;
};

// freestanding append functions allows user code to add append overrides
void strAppend(Str& str, char val);
void strAppend(Str& str, const char* val);

void strAppend(Str& str, bool val);
void strAppend(Str& str, signed char val);
void strAppend(Str& str, unsigned char val);

void strAppend(Str& str, short val);
void strAppend(Str& str, unsigned short val);

void strAppend(Str& str, int val);
void strAppend(Str& str, unsigned int val);

void strAppend(Str& str, long val);
void strAppend(Str& str, unsigned long val);

void strAppend(Str& str, long long val);
void strAppend(Str& str, unsigned long long val);

void strAppend(Str& str, float val);
void strAppend(Str& str, double val);

void strAppend(Str& str, const void* val);

}
