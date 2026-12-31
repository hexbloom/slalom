#pragma once

#include "core.h"
#include "mem.h"

namespace Game {

template<typename T>
class ArrayList {
public:
    ArrayList(Allocator allocator, usize capacity) {
        mData = static_cast<T*>(allocator.allocBytes(sizeof(T) * capacity, alignof(T)));
        mSize = 0;
        mCapacity = capacity;
        mAllocator = allocator;
    }
    
    ArrayList(const ArrayList& other) : ArrayList(other.mAllocator, other.mCapacity) {
        for (usize i = 0; i < mSize; ++i) {
            mData[i] = other.mData[i];
        } 
        mSize = other.mSize;
    }

    ArrayList& operator=(const ArrayList& other) {
        mAllocator.freeBytes(mData);
        *this = ArrayList(other);
        return *this;
    }

    ArrayList(ArrayList&& other) {
        mData = other.mData;
        mSize = other.mSize;
        mCapacity = other.mCapacity;
        mAllocator = other.mAllocator;

        other.mData = nullptr;
        other.mSize = 0;
        other.mCapacity = 0;
        other.mAllocator = {};
    }

    ArrayList& operator=(ArrayList&& other) {
        *this = ArrayList(other);
        return *this;
    }

    ~ArrayList() {
        mAllocator.freeBytes(mData);
    }

    T& operator[](usize index) {
        return mData[index];
    }

    const T& operator[](usize index) const {
        return mData[index];
    }

    void push(const T& data) {
        if (mSize >= mCapacity) {
            reserve(mCapacity << 1);
        }

        mData[mSize] = data;
        mSize++;
    }

    void reserve(usize newCapacity) {
        if (newCapacity <= mCapacity) {
            return;
        }

        T* newData = static_cast<T*>(mAllocator.allocBytes(sizeof(T) * newCapacity, alignof(T)));
        if (mSize > 0) {
            memmove(newData, mData, sizeof(T) * mSize);
        }
        mAllocator.freeBytes(mData);
        mData = newData;
        mCapacity = newCapacity;
    }

    inline usize size() const { return mSize; }
    inline usize capacity() const { return mCapacity; }
    inline bool empty() const { return size() == 0; }

private:
    T* mData;
    usize mSize;
    usize mCapacity;
    Allocator mAllocator;
};

}
