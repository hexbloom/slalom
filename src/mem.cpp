#include "mem.h"
#include "err.h"
#include "platform.h"

namespace Game {

void Mem::init(usize totalCapacity, usize align) {
    mBasePtr = platformMemAlloc(totalCapacity, align);
    if (mBasePtr == nullptr) {
        return;
    }
    mTotalCapacity = totalCapacity;
}

}
