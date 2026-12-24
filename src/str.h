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
    void strAppend(Str& str, char c);
    void strAppend(Str& str, const char* cStr);
}
