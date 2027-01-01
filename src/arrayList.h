#pragma once

#include "core.h"
#include "mem.h"

namespace Game {

template<typename T>
class ArrayList {
public:
    ArrayList() {
        mData = nullptr;
        mSize = 0;
        mCapacity = 0;
        mAllocator = {};
    }

    ArrayList(Allocator allocator) : ArrayList(allocator, INITIAL_CAPACITY) {}
    ArrayList(Allocator allocator, usize capacity) {
        mData = static_cast<T*>(allocator.allocBytes(sizeof(T) * capacity, alignof(T)));
        mSize = 0;
        mCapacity = capacity;
        mAllocator = allocator;
    }
    
    ArrayList(const ArrayList& other) {
        *this = other;
    }

    ArrayList& operator=(const ArrayList& other) {
        if (&other == this) {
            return *this;
        }

        Allocator allocatorCopy = other.mAllocator;
        T* dataCopy = nullptr;
        if (other.mCapacity > 0) {
            dataCopy = static_cast<T*>(allocatorCopy.allocBytes(sizeof(T) * other.mCapacity, alignof(T)));
            if (dataCopy == nullptr) {
                return *this;
            }

            for (usize i = 0; i < other.mSize; ++i) {
                new(&dataCopy[i]) T(other.mData[i]);
            } 
        }

        clear();
        if (mData != nullptr) {
            mAllocator.freeBytes(mData);
        }

        mData = dataCopy;
        mSize = other.mSize;
        mCapacity = other.mCapacity;
        mAllocator = allocatorCopy;

        return *this;
    }

    ArrayList(ArrayList&& other) {
        *this = static_cast<ArrayList&&>(other);
    }

    ArrayList& operator=(ArrayList&& other) {
        if (&other == this) {
            return *this;
        }

        clear();
        if (mData != nullptr) {
            mAllocator.freeBytes(mData);
        }

        mData = other.mData;
        mSize = other.mSize;
        mCapacity = other.mCapacity;
        mAllocator = other.mAllocator;

        other.mData = nullptr;
        other.mSize = 0;
        other.mCapacity = 0;

        return *this;
    }

    ~ArrayList() {
        clear();
        if (mData != nullptr) {
            mAllocator.freeBytes(mData);
        }
    }

    T& operator[](usize index) {
        return mData[index];
    }

    const T& operator[](usize index) const {
        return mData[index];
    }

    void push(const T& data) {
        if (mSize >= mCapacity) {
            usize newCapacity = mCapacity == 0 ? INITIAL_CAPACITY : mCapacity * 2;
            if (!reserve(newCapacity)) {
                return;
            }
        }

        new (&mData[mSize]) T(data);
        mSize++;
    }

    bool reserve(usize newCapacity) {
        if (!mAllocator.isValid() || newCapacity <= mCapacity) {
            return false;
        }

        T* newData = static_cast<T*>(mAllocator.allocBytes(sizeof(T) * newCapacity, alignof(T)));
        if (newData == nullptr) {
            return false;
        }
        for (usize i = 0; i < mSize; ++i) {
            new(&newData[i]) T(static_cast<T&&>(mData[i]));
            mData[i].~T();
        }
        mAllocator.freeBytes(mData);
        mData = newData;
        mCapacity = newCapacity;

        return true;
    }

    void clear() {
        if (mData == nullptr) {
            return;
        }

        while (mSize > 0) {
            mData[mSize - 1].~T();
            mSize--;
        }
    }

    inline const T* data() const { return mData; }
    inline usize size() const { return mSize; }
    inline usize capacity() const { return mCapacity; }
    inline bool isEmpty() const { return size() == 0; }

private:
    static constexpr usize INITIAL_CAPACITY = 4;

    T* mData = nullptr;
    usize mSize = 0;
    usize mCapacity = 0;
    Allocator mAllocator;
};

}
