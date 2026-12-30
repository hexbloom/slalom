#include "mem.h"
#include "core.h"
#include "log.h"

namespace Game {
    ArenaAllocator* ArenaAllocator::create(Allocator allocator, usize capacity, usize align) {
        void* basePtr = allocator.allocBytes(capacity, align);
        if (basePtr == nullptr) {
            return nullptr; 
        }

        ArenaAllocator* arena = allocator.create<ArenaAllocator>(basePtr, capacity);
        if (arena == nullptr) {
            allocator.freeBytes(basePtr);
        }

        return arena;
    }

    void* ArenaAllocator::alloc(usize size, usize align) {
        if (size == 0 || !isPowerOfTwo(align)) {
            logErr("invalid size or align! size: ", size, " , align: ", align);
            return nullptr;
        }

        usize remaining = mCapacity - mSize;

        uptr start = reinterpret_cast<uptr>(mBasePtr) + mSize;
        uptr startAligned = alignUp(start, align);
        usize alignPadding = startAligned - start;

        if (alignPadding > remaining || size > remaining - alignPadding) {
            logErr("arena allocator out of mem! exceeded capacity ", mCapacity);
            return nullptr;
        }

        mSize += alignPadding + size;
        return reinterpret_cast<void*>(startAligned);
    }

    void ArenaAllocator::free(void* data) {
        (void)data;
    }

    Allocator Mem::newArena(usize capacity, usize align) {
        ArenaAllocator* arena = ArenaAllocator::create(mAllocator, capacity, align);
        if (arena == nullptr) {
            logErr("failed to create new arena!");
            return {};
        }
        return arena->allocator();
    }
}
