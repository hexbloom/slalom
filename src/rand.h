#pragma once

#include "time.h"

namespace Game {

class Rand {
    Rand() : Rand(timeElapsed()) {}
    Rand(u64 seed);

    u64 nextRaw();
    float next();

    float range(float min, float max); 
    int rangeInt(int min, int max);

private:
    u64 mData[4];
};

}
