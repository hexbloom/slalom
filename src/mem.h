#pragma once

#include "core.h"


namespace Game {

struct Allocator {
    template <typename T, typename ...Args>
    T* create(Args&&... args) {
        void* ptr = alloc(sizeof(T), alignof(T));
        if (ptr == nullptr) {
            return nullptr;
        }
        return new(ptr) T(static_cast<Args&&>(args)...);
    }
    
    template <typename T>
    void destroy(T* ptr) {
        if (ptr == nullptr) {
            return;
        }
        ptr->~T();
        free(ptr);
    }

    inline void* alloc(usize size, usize align) { 
        return allocFn == nullptr ? nullptr : allocFn(ctx, size, align);
    }

    inline void free(void* ptr) { 
        if (freeFn != nullptr) {
            freeFn(ctx, ptr); 
        }
    }

    void* (*allocFn)(void* ctx, usize size, usize align);
    void (*freeFn)(void* ctx, void* ptr);
    void* ctx;
};

class ArenaAllocator {
public:
    ArenaAllocator(void* basePtr, usize capacity) : mBasePtr(basePtr), mSize(0), mCapacity(capacity) {}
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

    void* mBasePtr;
    usize mSize;
    usize mCapacity;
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

}
