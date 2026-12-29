#include "mem.h"
#include "core.h"
#include "log.h"

namespace Game {
    ArenaAllocator* ArenaAllocator::create(Allocator allocator, usize capacity, usize align) {
        void* basePtr = allocator.alloc(capacity, align);
        if (basePtr == nullptr) {
            return nullptr; 
        }

        return allocator.create<ArenaAllocator>(basePtr, capacity);
    }

    void* ArenaAllocator::alloc(usize size, usize align) {
        uptr baseOffset = reinterpret_cast<uptr>(mBasePtr);
        uptr alignedOffset = alignUp(baseOffset + mSize, align);
        usize alignedSize = alignedOffset + size - baseOffset;

        if (alignedSize > mCapacity) {
            logErr("arena allocator out of mem! exceeded capacity ", mCapacity);
            return nullptr;
        }

        mSize = alignedSize;
        return reinterpret_cast<void*>(alignedOffset);
    }

    void ArenaAllocator::free(void* data) {
        (void)data;
    }

    Allocator Mem::newArena(usize capacity, usize align) {
        ArenaAllocator* arena = ArenaAllocator::create(mAllocator, capacity, align);
        if (arena == nullptr) {
            return {};
        }
        return arena->allocator();
    }
}
