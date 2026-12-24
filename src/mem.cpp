#include "mem.h"
#include "err.h"
#include "platform.h"

namespace Game {
    void Mem::init(usize totalCapacity, usize align) {
        mBasePtr = platformAlloc(totalCapacity, align);
        if (mBasePtr == nullptr) {
            errPush("mem", "failed to alloc platform mem");
            return;
        }
        mTotalCapacity = totalCapacity;
    }
}
