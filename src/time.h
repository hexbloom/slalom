#pragma once

#include "types.h"

namespace Game {
    constexpr f64 DELTA_TIME = 1.0 / 60.0;
    constexpr f64 MAX_DELTA_TIME = 0.25;

    f64 timeElapsed();
}
