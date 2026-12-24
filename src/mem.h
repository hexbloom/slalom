#pragma once

#include "core.h"

namespace Game {
    class Mem {
    public:
        Mem() : mBasePtr(nullptr), mTotalCapacity(0) {}

        void init(usize totalCapacity, usize align);
    private:
        void* mBasePtr;
        usize mTotalCapacity;
    };
}
