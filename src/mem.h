#pragma once

#include "core.h"
#include "log.h"

namespace Game {

struct Allocator {
    template <typename T, typename ...Args>
    T* create(Args&&... args) {
        void* ptr = allocBytes(sizeof(T), alignof(T));
        if (ptr == nullptr) {
            return nullptr;
        }
        return new(ptr) T(static_cast<Args&&>(args)...);
    }

    template <typename T, typename ...Args>
    T* createArray(usize count, Args&&... args) {
        T* ptr = reinterpret_cast<T*>(allocBytes(sizeof(T) * count, alignof(T)));
        if (ptr == nullptr) {
            return nullptr;
        }
        for (usize i = 0; i < count; ++i) {
            new (&ptr[i]) T(static_cast<Args&&>(args)...);
        }
        return ptr;
    }
    
    template <typename T>
    void destroy(T* ptr) {
        if (ptr == nullptr) {
            return;
        }
        ptr->~T();
        freeBytes(ptr);
    }

    template <typename T>
    void destroyArray(usize count, T* ptr) {
        if (ptr == nullptr) {
            return;
        }
        for (usize i = count; i > 0; --i) {
            ptr[i - 1].~T();
        }
        freeBytes(ptr);
    }

    inline void* allocBytes(usize size, usize align) { 
        if (allocFn == nullptr) {
            logErr("allocator failed to alloc: no alloc fn!");
            return nullptr;
        }

        return allocFn(ctx, size, align);
    }

    inline void freeBytes(void* ptr) { 
        if (freeFn == nullptr) {
            logErr("allocator failed to free: no free fn!");
            return;
        }

        freeFn(ctx, ptr); 
    }

    inline bool isValid() const {
        return allocFn != nullptr && freeFn != nullptr;
    }

    void* (*allocFn)(void* ctx, usize size, usize align);
    void (*freeFn)(void* ctx, void* ptr);
    void* ctx;
};

class ArenaAllocator {
public:
    ArenaAllocator(void* basePtr, usize capacity) : mBasePtr(basePtr), mCapacity(capacity) {}
    ArenaAllocator(const ArenaAllocator&) = delete;
    ArenaAllocator& operator=(const ArenaAllocator&) = delete;
    ArenaAllocator(ArenaAllocator&&) = delete;
    ArenaAllocator& operator=(ArenaAllocator&&) = delete;

    static ArenaAllocator* create(Allocator allocator, usize capacity, usize align);

    usize size() const { return mSize; }
    usize capacity() const { return mCapacity; }

    inline void reset() { mSize = 0; }

    inline Allocator allocator() { return { alloc, free, this }; }

private:
    inline static void* alloc(void* ctx, usize size, usize align) {
        return reinterpret_cast<ArenaAllocator*>(ctx)->alloc(size, align);
    }

    inline static void free(void* ctx, void* ptr) {
        reinterpret_cast<ArenaAllocator*>(ctx)->free(ptr);
    }

    void* alloc(usize size, usize align);
    void free(void* ptr);

    void* mBasePtr = nullptr;
    usize mSize = 0;
    usize mCapacity = 0;
};

class Mem {
public:
    Mem(void* basePtr, usize capacity) : mArena(basePtr, capacity), mAllocator(mArena.allocator()) {}
    Mem(const Mem&) = delete;
    Mem& operator=(const Mem&) = delete;
    Mem(Mem&&) = delete;
    Mem& operator=(Mem&&) = delete;

    usize size() const { return mArena.size(); }
    usize capacity() const { return mArena.capacity(); }

    Allocator newArena(usize capacity, usize align);

private:
    ArenaAllocator mArena;
    Allocator mAllocator;
};

void* memAlloc(usize size, usize align);

}
